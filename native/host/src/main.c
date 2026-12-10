#define _XOPEN_SOURCE 700

#include <gtk/gtk.h>
#include <webkit/webkit.h>
#include <glib/gstdio.h>
#include <stdlib.h>

typedef struct {
    GtkApplication *application;
    GtkWidget *window;
    WebKitWebView *web_view;
    gchar *shell_root;
} RedroHost;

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
    webkit_settings_set_enable_developer_extras(settings, FALSE);

    host->web_view = WEBKIT_WEB_VIEW(g_object_new(
        WEBKIT_TYPE_WEB_VIEW,
        "web-context", context,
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
    g_object_unref(settings);
    g_object_unref(context);

    if (host->window != NULL) {
        gtk_window_present(GTK_WINDOW(host->window));
    }
}

int main(int argc, char **argv) {
    RedroHost host = {0};
    host.shell_root = g_canonicalize_filename(
        REDRO_DATA_DIR G_DIR_SEPARATOR_S "desktop" G_DIR_SEPARATOR_S "prototype",
        NULL);

    host.application = gtk_application_new(
        "org.redro.desktop", G_APPLICATION_DEFAULT_FLAGS);

    g_signal_connect(host.application, "activate",
                     G_CALLBACK(on_activate), &host);

    int status = g_application_run(G_APPLICATION(host.application),
                                   argc, argv);

    g_clear_pointer(&host.shell_root, g_free);
    g_object_unref(host.application);
    return status;
}
