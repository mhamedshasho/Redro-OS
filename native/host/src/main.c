#define _XOPEN_SOURCE 700

#include <gtk/gtk.h>
#include <webkit/webkit.h>
#include <jsc/jsc.h>
#include <json-glib/json-glib.h>
#include <glib/gstdio.h>
#include <redro_bridge.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/sysinfo.h>
#include <sys/statvfs.h>
#include <sys/utsname.h>
#include <unistd.h>

#include "app_catalog.h"

typedef struct {
    GtkApplication *application;
    GtkWidget *window;
    WebKitWebView *web_view;
    gchar *shell_root;
    GHashTable *recent_request_ids;
    gint64 request_window_started;
    guint request_count;
} RedroHost;

static gboolean accept_bridge_request(RedroHost *host,
                                      const gchar *request_id,
                                      gboolean *rate_limited) {
    gint64 now = g_get_monotonic_time();
    *rate_limited = FALSE;

    if (host->request_window_started == 0 ||
        now - host->request_window_started >= G_TIME_SPAN_MINUTE) {
        host->request_window_started = now;
        host->request_count = 0;
        g_hash_table_remove_all(host->recent_request_ids);
    }

    if (g_hash_table_contains(host->recent_request_ids, request_id)) {
        return FALSE;
    }

    if (host->request_count >= 60) {
        *rate_limited = TRUE;
        return FALSE;
    }

    g_hash_table_add(host->recent_request_ids, g_strdup(request_id));
    host->request_count++;
    return TRUE;
}

static gboolean is_shell_resource_uri(const gchar *uri, const gchar *shell_root) {
    if (uri == NULL || shell_root == NULL) {
        return FALSE;
    }

    gchar *scheme = g_uri_parse_scheme(uri);
    gboolean is_file = g_strcmp0(scheme, "file") == 0;
    g_free(scheme);

    if (!is_file) {
        return FALSE;
    }

    gchar *hostname = NULL;
    GError *error = NULL;
    gchar *path = g_filename_from_uri(uri, &hostname, &error);

    if (path == NULL || error != NULL || (hostname != NULL && hostname[0] != '\0')) {
        g_clear_error(&error);
        g_free(hostname);
        g_free(path);
        return FALSE;
    }

    gchar *resolved_path = realpath(path, NULL);
    gchar *resolved_root = realpath(shell_root, NULL);
    gchar *root_prefix = resolved_root == NULL
        ? NULL
        : g_str_has_suffix(resolved_root, G_DIR_SEPARATOR_S)
            ? g_strdup(resolved_root)
            : g_strconcat(resolved_root, G_DIR_SEPARATOR_S, NULL);
    gboolean allowed = resolved_path != NULL && root_prefix != NULL &&
        g_str_has_prefix(resolved_path, root_prefix);

    free(resolved_path);
    free(resolved_root);
    g_free(root_prefix);
    g_free(hostname);
    g_free(path);
    return allowed;
}

static void send_bridge_response(RedroHost *host,
                                 const gchar *request_id,
                                 gboolean ok,
                                 JsonNode *result,
                                 const gchar *error_code) {
    if (host->web_view == NULL || request_id == NULL) {
        if (result != NULL) {
            json_node_unref(result);
        }
        return;
    }

    JsonBuilder *builder = json_builder_new();
    json_builder_begin_object(builder);
    json_builder_set_member_name(builder, "version");
    json_builder_add_int_value(builder, 1);
    json_builder_set_member_name(builder, "requestId");
    json_builder_add_string_value(builder, request_id);
    json_builder_set_member_name(builder, "ok");
    json_builder_add_boolean_value(builder, ok);

    if (ok && result != NULL) {
        json_builder_set_member_name(builder, "result");
        json_builder_add_value(builder, result);
    } else {
        if (result != NULL) {
            json_node_unref(result);
        }
        json_builder_set_member_name(builder, "error");
        json_builder_begin_object(builder);
        json_builder_set_member_name(builder, "code");
        json_builder_add_string_value(
            builder, error_code != NULL ? error_code : "NATIVE_OPERATION_FAILED");
        json_builder_set_member_name(builder, "message");
        json_builder_add_string_value(builder, "The native operation could not be completed.");
        json_builder_end_object(builder);
    }

    json_builder_end_object(builder);

    JsonGenerator *generator = json_generator_new();
    JsonNode *response_node = json_builder_get_root(builder);
    json_generator_set_root(generator, response_node);
    gchar *response_json = json_generator_to_data(generator, NULL);
    gchar *script = g_strdup_printf(
        "window.__redroNativeResponse(%s);", response_json);

    webkit_web_view_evaluate_javascript(
        host->web_view, script, -1, NULL, NULL, NULL, NULL, NULL);

    g_free(script);
    g_free(response_json);
    json_node_unref(response_node);
    g_object_unref(generator);
    g_object_unref(builder);
}

static guint64 previous_cpu_total = 0;
static guint64 previous_cpu_idle = 0;

static gboolean read_cpu_usage(gdouble *usage) {
    gchar *contents = NULL;
    if (!g_file_get_contents("/proc/stat", &contents, NULL, NULL)) {
        return FALSE;
    }

    guint64 user = 0, nice = 0, system = 0, idle = 0;
    guint64 iowait = 0, irq = 0, softirq = 0, steal = 0;
    gboolean parsed = sscanf(contents,
        "cpu %" G_GUINT64_FORMAT " %" G_GUINT64_FORMAT " %" G_GUINT64_FORMAT
        " %" G_GUINT64_FORMAT " %" G_GUINT64_FORMAT " %" G_GUINT64_FORMAT
        " %" G_GUINT64_FORMAT " %" G_GUINT64_FORMAT,
        &user, &nice, &system, &idle, &iowait, &irq, &softirq, &steal) == 8;
    g_free(contents);
    if (!parsed) return FALSE;

    guint64 total = user + nice + system + idle + iowait + irq + softirq + steal;
    guint64 idle_total = idle + iowait;
    if (previous_cpu_total > 0 && total > previous_cpu_total) {
        guint64 total_delta = total - previous_cpu_total;
        guint64 idle_delta = idle_total >= previous_cpu_idle
            ? idle_total - previous_cpu_idle : 0;
        *usage = 100.0 * (gdouble)(total_delta - MIN(total_delta, idle_delta)) /
                 (gdouble)total_delta;
        previous_cpu_total = total;
        previous_cpu_idle = idle_total;
        return TRUE;
    }

    previous_cpu_total = total;
    previous_cpu_idle = idle_total;
    return FALSE;
}

static guint64 read_available_memory(guint64 fallback) {
    gchar *contents = NULL;
    if (!g_file_get_contents("/proc/meminfo", &contents, NULL, NULL)) {
        return fallback;
    }

    guint64 available_kib = 0;
    gchar **lines = g_strsplit(contents, "\n", -1);
    for (guint index = 0; lines[index] != NULL; index++) {
        if (sscanf(lines[index], "MemAvailable: %" G_GUINT64_FORMAT " kB", &available_kib) == 1) {
            break;
        }
    }
    g_strfreev(lines);
    g_free(contents);
    return available_kib > 0 ? available_kib * 1024 : fallback;
}

static JsonNode *build_status_result(void) {
    struct sysinfo memory_info = {0};
    struct utsname kernel_info = {0};
    struct statvfs root_info = {0};
    gchar hostname[256] = "unknown";
    guint64 total_memory = 0;
    guint64 available_memory = 0;

    gethostname(hostname, sizeof(hostname) - 1);
    hostname[sizeof(hostname) - 1] = '\0';

    if (sysinfo(&memory_info) == 0) {
        total_memory = (guint64)memory_info.totalram * memory_info.mem_unit;
        available_memory = ((guint64)memory_info.freeram +
                            (guint64)memory_info.bufferram) * memory_info.mem_unit;
        available_memory = read_available_memory(available_memory);
    }

    JsonBuilder *builder = json_builder_new();
    json_builder_begin_object(builder);
    json_builder_set_member_name(builder, "platform");
    json_builder_add_string_value(builder, "linux");
    json_builder_set_member_name(builder, "nativeBridge");
    json_builder_add_boolean_value(builder, TRUE);
    json_builder_set_member_name(builder, "hostname");
    json_builder_add_string_value(builder, hostname);

    if (uname(&kernel_info) == 0) {
        json_builder_set_member_name(builder, "kernelRelease");
        json_builder_add_string_value(builder, kernel_info.release);
    }

    json_builder_set_member_name(builder, "memoryTotalBytes");
    json_builder_add_int_value(builder, (gint64)total_memory);
    json_builder_set_member_name(builder, "memoryAvailableBytes");
    json_builder_add_int_value(builder, (gint64)available_memory);

    gdouble cpu_usage = 0.0;
    if (read_cpu_usage(&cpu_usage)) {
        json_builder_set_member_name(builder, "cpuUsagePercent");
        json_builder_add_double_value(builder, CLAMP(cpu_usage, 0.0, 100.0));
    }

    guint64 disk_total = 0;
    guint64 disk_available = 0;
    if (statvfs("/", &root_info) == 0) {
        disk_total = (guint64)root_info.f_blocks * root_info.f_frsize;
        disk_available = (guint64)root_info.f_bavail * root_info.f_frsize;
    }
    json_builder_set_member_name(builder, "diskTotalBytes");
    json_builder_add_int_value(builder, (gint64)disk_total);
    json_builder_set_member_name(builder, "diskAvailableBytes");
    json_builder_add_int_value(builder, (gint64)disk_available);
    json_builder_end_object(builder);

    JsonNode *result = json_builder_get_root(builder);
    g_object_unref(builder);
    return result;
}

static JsonNode *build_app_list_result(void) {
    GPtrArray *applications = redro_app_catalog_list();
    JsonBuilder *builder = json_builder_new();

    json_builder_begin_object(builder);
    json_builder_set_member_name(builder, "apps");
    json_builder_begin_array(builder);

    for (guint index = 0; index < applications->len; index++) {
        const RedroAppInfo *app = g_ptr_array_index(applications, index);
        json_builder_begin_object(builder);
        json_builder_set_member_name(builder, "desktopId");
        json_builder_add_string_value(builder, app->desktop_id);
        json_builder_set_member_name(builder, "name");
        json_builder_add_string_value(builder, app->name);

        if (app->icon != NULL && app->icon[0] != '\0') {
            json_builder_set_member_name(builder, "icon");
            json_builder_add_string_value(builder, app->icon);
        }

        json_builder_end_object(builder);
    }

    json_builder_end_array(builder);
    json_builder_end_object(builder);

    JsonNode *result = json_builder_get_root(builder);
    g_object_unref(builder);
    g_ptr_array_unref(applications);
    return result;
}

static void on_script_message(WebKitUserContentManager *manager,
                              JSCValue *value,
                              gpointer user_data) {
    (void)manager;
    RedroHost *host = user_data;
    gchar *message = jsc_value_to_string(value);

    if (message == NULL) {
        g_warning("Rejected an empty native bridge message");
        return;
    }

    gsize message_length = strlen(message);
    gint validation = redro_bridge_validate_request(
        (const guint8 *)message, message_length);

    if (validation != 0) {
        g_warning("Rejected native bridge request (validator code %d)", validation);
        g_free(message);
        return;
    }

    JsonParser *parser = json_parser_new();
    GError *error = NULL;

    if (!json_parser_load_from_data(parser, message, (gssize)message_length, &error)) {
        g_warning("Could not parse validated bridge request: %s",
                  error != NULL ? error->message : "unknown parse error");
        g_clear_error(&error);
        g_object_unref(parser);
        g_free(message);
        return;
    }

    JsonObject *request = json_node_get_object(json_parser_get_root(parser));
    const gchar *request_id = json_object_get_string_member(request, "requestId");
    const gchar *method = json_object_get_string_member(request, "method");
    gboolean rate_limited = FALSE;
    if (!accept_bridge_request(host, request_id, &rate_limited)) {
        if (rate_limited) {
            send_bridge_response(host, request_id, FALSE, NULL, "RATE_LIMITED");
        }
        g_object_unref(parser);
        g_free(message);
        return;
    }

    JsonNode *result = NULL;
    gboolean ok = FALSE;
    const gchar *failure_code = "UNSUPPORTED_REQUEST";

    if (g_strcmp0(method, "system.getStatus") == 0) {
        result = build_status_result();
        ok = TRUE;
    } else if (g_strcmp0(method, "apps.list") == 0) {
        result = build_app_list_result();
        ok = TRUE;
    } else if (g_strcmp0(method, "apps.launch") == 0) {
        JsonObject *params = json_object_get_object_member(request, "params");
        const gchar *desktop_id = json_object_get_string_member(params, "desktopId");

        if (redro_app_catalog_launch(desktop_id, &error)) {
            JsonBuilder *builder = json_builder_new();
            json_builder_begin_object(builder);
            json_builder_set_member_name(builder, "launched");
            json_builder_add_boolean_value(builder, TRUE);
            json_builder_end_object(builder);
            result = json_builder_get_root(builder);
            g_object_unref(builder);
            ok = TRUE;
        } else {
            failure_code = "APP_LAUNCH_FAILED";
            g_clear_error(&error);
        }
    }

    if (ok) {
        send_bridge_response(host, request_id, TRUE, result, NULL);
    } else {
        send_bridge_response(host, request_id, FALSE, NULL, failure_code);
    }
    g_object_unref(parser);
    g_free(message);
}

static gboolean on_decide_policy(WebKitWebView *web_view,
                                 WebKitPolicyDecision *decision,
                                 WebKitPolicyDecisionType type,
                                 gpointer user_data) {
    (void)web_view;
    RedroHost *host = user_data;

    if (type == WEBKIT_POLICY_DECISION_TYPE_NEW_WINDOW_ACTION) {
        g_warning("Blocked requests to open a separate browser window");
        webkit_policy_decision_ignore(decision);
        return TRUE;
    }

    if (type != WEBKIT_POLICY_DECISION_TYPE_NAVIGATION_ACTION) {
        return FALSE;
    }

    WebKitNavigationPolicyDecision *navigation =
        WEBKIT_NAVIGATION_POLICY_DECISION(decision);
    WebKitNavigationAction *action =
        webkit_navigation_policy_decision_get_navigation_action(navigation);
    WebKitURIRequest *request = webkit_navigation_action_get_request(action);
    const gchar *uri = webkit_uri_request_get_uri(request);

    if (is_shell_resource_uri(uri, host->shell_root)) {
        webkit_policy_decision_use(decision);
    } else {
        g_warning("Blocked navigation outside the packaged Redro shell");
        webkit_policy_decision_ignore(decision);
    }

    return TRUE;
}

static void on_web_process_terminated(WebKitWebView *web_view,
                                      WebKitWebProcessTerminationReason reason,
                                      gpointer user_data) {
    (void)web_view;
    (void)user_data;
    g_warning("Redro web process terminated (reason %d)", reason);
}

static void on_activate(GtkApplication *application, gpointer user_data) {
    RedroHost *host = user_data;

    if (host->window != NULL) {
        gtk_window_present(GTK_WINDOW(host->window));
        return;
    }

    host->window = gtk_application_window_new(application);
    gtk_window_set_title(GTK_WINDOW(host->window), "Redro OS");
    gtk_window_set_default_size(GTK_WINDOW(host->window), 1280, 800);

    WebKitWebContext *context = webkit_web_context_new();
    WebKitSettings *settings = webkit_settings_new();
    WebKitUserContentManager *content_manager = webkit_user_content_manager_new();
    webkit_settings_set_enable_developer_extras(settings, FALSE);

    if (!webkit_user_content_manager_register_script_message_handler(
            content_manager, "redro", NULL)) {
        g_critical("Could not register the Redro native message handler");
        gtk_window_destroy(GTK_WINDOW(host->window));
        host->window = NULL;
        g_object_unref(content_manager);
        g_object_unref(settings);
        g_object_unref(context);
        return;
    }

    g_signal_connect(content_manager, "script-message-received::redro",
                     G_CALLBACK(on_script_message), host);

    host->web_view = WEBKIT_WEB_VIEW(g_object_new(
        WEBKIT_TYPE_WEB_VIEW,
        "web-context", context,
        "user-content-manager", content_manager,
        NULL));
    webkit_web_view_set_settings(host->web_view, settings);

    g_signal_connect(host->web_view, "decide-policy",
                     G_CALLBACK(on_decide_policy), host);
    g_signal_connect(host->web_view, "web-process-terminated",
                     G_CALLBACK(on_web_process_terminated), host);

    gtk_window_set_child(GTK_WINDOW(host->window), GTK_WIDGET(host->web_view));

    gchar *shell_path = g_build_filename(host->shell_root, "index.html", NULL);
    gchar *shell_uri = g_filename_to_uri(shell_path, NULL, NULL);

    if (shell_uri == NULL) {
        g_critical("Could not convert Redro shell path to a local URI");
        gtk_window_destroy(GTK_WINDOW(host->window));
        host->window = NULL;
    } else {
        webkit_web_view_load_uri(host->web_view, shell_uri);
    }

    g_free(shell_uri);
    g_free(shell_path);
    g_object_unref(content_manager);
    g_object_unref(settings);
    g_object_unref(context);

    if (host->window != NULL) {
        gtk_window_present(GTK_WINDOW(host->window));
    }
}

int main(int argc, char **argv) {
    RedroHost host = {0};
    host.shell_root = g_canonicalize_filename(REDRO_SHELL_DIR, NULL);

    host.recent_request_ids = g_hash_table_new_full(
        g_str_hash, g_str_equal, g_free, NULL);
    host.application = gtk_application_new(
        "org.redro.desktop", G_APPLICATION_DEFAULT_FLAGS);

    g_signal_connect(host.application, "activate",
                     G_CALLBACK(on_activate), &host);

    int status = g_application_run(G_APPLICATION(host.application),
                                   argc, argv);

    g_clear_pointer(&host.shell_root, g_free);
    g_clear_pointer(&host.recent_request_ids, g_hash_table_unref);
    g_object_unref(host.application);
    return status;
}
