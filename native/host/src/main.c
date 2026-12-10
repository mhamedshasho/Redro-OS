#include <gtk/gtk.h>
#include <webkit/webkit.h>
#include <glib/gstdio.h>

typedef struct {
    GtkApplication *application;
    GtkWidget *window;
    WebKitWebView *web_view;
} RedroHost;

static gboolean is_local_shell_uri(const gchar *uri) {
    if (uri == NULL) {
        return FALSE;
    }

    gchar *scheme = g_uri_parse_scheme(uri);
    gboolean allowed = scheme != NULL && g_strcmp0(scheme, "file") == 0;
    g_free(scheme);
    return allowed;
}

static gboolean on_decide_policy(WebKitWebView *web_view,
                                 WebKitPolicyDecision *decision,
                                 WebKitPolicyDecisionType type,
                                 gpointer user_data) {
    (void)web_view;
    (void)user_data;

    if (type != WEBKIT_POLICY_DECISION_TYPE_NAVIGATION_ACTION) {
        return FALSE;
    }

    WebKitNavigationPolicyDecision *navigation =
        WEBKIT_NAVIGATION_POLICY_DECISION(decision);
    WebKitURIRequest *request =
        webkit_navigation_policy_decision_get_request(navigation);
    const gchar *uri = webkit_uri_request_get_uri(request);

    if (is_local_shell_uri(uri)) {
        webkit_policy_decision_use(decision);
    } else {
        g_warning("Blocked non-local navigation from Redro desktop shell");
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
    webkit_settings_set_enable_write_console_messages_to_stdout(settings, FALSE);

    host->web_view = WEBKIT_WEB_VIEW(
        webkit_web_view_new_with_context(context));
    webkit_web_view_set_settings(host->web_view, settings);

    g_signal_connect(host->web_view, "decide-policy",
                     G_CALLBACK(on_decide_policy), host);
    g_signal_connect(host->web_view, "web-process-terminated",
                     G_CALLBACK(on_web_process_terminated), host);

    gtk_window_set_child(GTK_WINDOW(host->window), GTK_WIDGET(host->web_view));

    gchar *shell_path = g_build_filename(REDRO_DATA_DIR,
                                         "desktop", "prototype", "index.html",
                                         NULL);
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
    host.application = gtk_application_new(
        "org.redro.desktop", G_APPLICATION_DEFAULT_FLAGS);

    g_signal_connect(host.application, "activate",
                     G_CALLBACK(on_activate), &host);

    int status = g_application_run(G_APPLICATION(host.application),
                                   argc, argv);

    g_object_unref(host.application);
    return status;
}
