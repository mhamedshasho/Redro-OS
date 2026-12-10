#define _XOPEN_SOURCE 700

#include <gtk/gtk.h>
#include <json-glib/json-glib.h>
#include <redro_bridge.h>
#include <sys/statvfs.h>
#include <sys/sysinfo.h>
#include <sys/utsname.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>

#include "app_catalog.h"

typedef struct {
    GtkApplication *application;
    GtkWidget *window;
    GtkWidget *content;
    GtkWidget *status_label;
    GtkWidget *app_list;
    GtkWidget *search_entry;
    GPtrArray *applications;
} RedroHost;

static GtkWidget *make_card(const gchar *title, const gchar *value) {
    GtkWidget *frame = gtk_frame_new(NULL);
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 6);
    GtkWidget *heading = gtk_label_new(title);
    GtkWidget *detail = gtk_label_new(value);
    gtk_widget_add_css_class(frame, "redro-card");
    gtk_widget_add_css_class(heading, "dim-label");
    gtk_widget_add_css_class(detail, "title-2");
    gtk_label_set_xalign(GTK_LABEL(heading), 0.0f);
    gtk_label_set_xalign(GTK_LABEL(detail), 0.0f);
    gtk_widget_set_margin_start(box, 16);
    gtk_widget_set_margin_end(box, 16);
    gtk_widget_set_margin_top(box, 14);
    gtk_widget_set_margin_bottom(box, 14);
    gtk_box_append(GTK_BOX(box), heading);
    gtk_box_append(GTK_BOX(box), detail);
    gtk_frame_set_child(GTK_FRAME(frame), box);
    return frame;
}

static void clear_content(RedroHost *host) {
    GtkWidget *child;
    while ((child = gtk_widget_get_first_child(host->content)) != NULL) {
        gtk_box_remove(GTK_BOX(host->content), child);
    }
}

static gchar *format_bytes(guint64 bytes) {
    static const gchar *units[] = {"B", "KB", "MB", "GB", "TB"};
    gdouble value = (gdouble)bytes;
    guint unit = 0;
    while (value >= 1024.0 && unit < G_N_ELEMENTS(units) - 1) {
        value /= 1024.0;
        unit++;
    }
    return g_strdup_printf("%.1f %s", value, units[unit]);
}

static void show_dashboard(RedroHost *host) {
    clear_content(host);
    GtkWidget *title = gtk_label_new("Welcome to Redro");
    gtk_widget_add_css_class(title, "title-1");
    gtk_label_set_xalign(GTK_LABEL(title), 0.0f);
    gtk_box_append(GTK_BOX(host->content), title);

    struct sysinfo info = {0};
    struct utsname kernel = {0};
    struct statvfs disk = {0};
    guint64 total = 0;
    guint64 free_memory = 0;
    guint64 disk_free = 0;

    if (sysinfo(&info) == 0) {
        total = (guint64)info.totalram * info.mem_unit;
        free_memory = ((guint64)info.freeram + (guint64)info.bufferram) * info.mem_unit;
    }
    if (statvfs("/", &disk) == 0) {
        disk_free = (guint64)disk.f_bavail * disk.f_frsize;
    }

    gchar *memory = format_bytes(total);
    gchar *available = format_bytes(free_memory);
    gchar *storage = format_bytes(disk_free);
    gchar *kernel_text = uname(&kernel) == 0
        ? g_strdup(kernel.release) : g_strdup("Unavailable");

    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 12);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 12);
    gtk_widget_set_hexpand(grid, TRUE);
    gtk_grid_attach(GTK_GRID(grid), make_card("Total memory", memory), 0, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), make_card("Available memory", available), 1, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), make_card("Root free storage", storage), 0, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), make_card("Linux kernel", kernel_text), 1, 1, 1, 1);
    gtk_box_append(GTK_BOX(host->content), grid);

    g_free(memory);
    g_free(available);
    g_free(storage);
    g_free(kernel_text);
}

static void launch_application(GtkButton *button, gpointer user_data) {
    RedroHost *host = user_data;
    const gchar *desktop_id = g_object_get_data(G_OBJECT(button), "desktop-id");
    GError *error = NULL;
    if (!redro_app_catalog_launch(desktop_id, &error)) {
        gtk_label_set_text(GTK_LABEL(host->status_label),
                           error != NULL ? error->message : "Could not launch application");
        g_clear_error(&error);
        return;
    }
    gtk_label_set_text(GTK_LABEL(host->status_label), "Application launched");
}

static void populate_applications(RedroHost *host) {
    GtkWidget *child;
    while ((child = gtk_widget_get_first_child(host->app_list)) != NULL) {
        gtk_list_box_remove(GTK_LIST_BOX(host->app_list), child);
    }

    const gchar *query = host->search_entry != NULL
        ? gtk_editable_get_text(GTK_EDITABLE(host->search_entry)) : "";
    for (guint i = 0; i < host->applications->len; i++) {
        RedroAppInfo *app = g_ptr_array_index(host->applications, i);
        if (query[0] != '\0' &&
            g_str_match_string(query, app->name, TRUE) == FALSE) {
            continue;
        }

        GtkWidget *row = gtk_list_box_row_new();
        GtkWidget *line = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
        GtkWidget *name = gtk_label_new(app->name);
        GtkWidget *button = gtk_button_new_with_label("Open");
        gtk_widget_set_hexpand(name, TRUE);
        gtk_label_set_xalign(GTK_LABEL(name), 0.0f);
        gtk_box_append(GTK_BOX(line), name);
        gtk_box_append(GTK_BOX(line), button);
        gtk_list_box_row_set_child(GTK_LIST_BOX_ROW(row), line);
        g_object_set_data_full(G_OBJECT(button), "desktop-id",
                               g_strdup(app->desktop_id), g_free);
        g_signal_connect(button, "clicked", G_CALLBACK(launch_application), host);
        gtk_list_box_append(GTK_LIST_BOX(host->app_list), row);
    }
}

static void on_search_changed(GtkEditable *editable, gpointer user_data) {
    (void)editable;
    populate_applications(user_data);
}

static void show_apps(RedroHost *host) {
    clear_content(host);
    GtkWidget *title = gtk_label_new("Applications");
    gtk_widget_add_css_class(title, "title-1");
    gtk_label_set_xalign(GTK_LABEL(title), 0.0f);
    host->search_entry = gtk_search_entry_new();
    gtk_search_entry_set_placeholder_text(GTK_SEARCH_ENTRY(host->search_entry),
                                           "Search installed applications");
    g_signal_connect(host->search_entry, "search-changed",
                     G_CALLBACK(on_search_changed), host);
    host->app_list = gtk_list_box_new();
    gtk_list_box_set_selection_mode(GTK_LIST_BOX(host->app_list), GTK_SELECTION_NONE);
    gtk_box_append(GTK_BOX(host->content), title);
    gtk_box_append(GTK_BOX(host->content), host->search_entry);
    gtk_box_append(GTK_BOX(host->content), host->app_list);
    populate_applications(host);
}

static void show_page(GtkButton *button, gpointer user_data) {
    RedroHost *host = user_data;
    const gchar *page = g_object_get_data(G_OBJECT(button), "page");
    if (g_strcmp0(page, "apps") == 0) {
        show_apps(host);
    } else {
        show_dashboard(host);
    }
}

static void on_activate(GtkApplication *application, gpointer user_data) {
    RedroHost *host = user_data;
    if (host->window != NULL) {
        gtk_window_present(GTK_WINDOW(host->window));
        return;
    }

    host->applications = redro_app_catalog_list();
    host->window = gtk_application_window_new(application);
    gtk_window_set_title(GTK_WINDOW(host->window), "Redro OS");
    gtk_window_set_default_size(GTK_WINDOW(host->window), 1120, 760);

    GtkWidget *root = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    GtkWidget *sidebar = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    GtkWidget *brand = gtk_label_new("REDRO");
    GtkWidget *home = gtk_button_new_with_label("Overview");
    GtkWidget *apps = gtk_button_new_with_label("Applications");
    GtkWidget *main = gtk_box_new(GTK_ORIENTATION_VERTICAL, 18);
    GtkWidget *header = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 12);
    GtkWidget *heading = gtk_label_new("Redro Desktop");
    GtkWidget *scroller = gtk_scrolled_window_new();

    gtk_widget_set_size_request(sidebar, 220, -1);
    gtk_widget_add_css_class(sidebar, "redro-sidebar");
    gtk_widget_add_css_class(brand, "title-1");
    gtk_widget_add_css_class(heading, "title-2");
    gtk_label_set_xalign(GTK_LABEL(heading), 0.0f);
    gtk_widget_set_hexpand(heading, TRUE);
    gtk_widget_set_margin_start(sidebar, 18);
    gtk_widget_set_margin_end(sidebar, 18);
    gtk_widget_set_margin_top(sidebar, 24);
    gtk_widget_set_margin_bottom(sidebar, 18);
    gtk_widget_set_margin_start(main, 24);
    gtk_widget_set_margin_end(main, 24);
    gtk_widget_set_margin_top(main, 20);
    gtk_widget_set_margin_bottom(main, 20);
    gtk_widget_set_hexpand(main, TRUE);
    gtk_widget_set_vexpand(main, TRUE);
    gtk_widget_set_hexpand(scroller, TRUE);
    gtk_widget_set_vexpand(scroller, TRUE);

    gtk_box_append(GTK_BOX(sidebar), brand);
    gtk_box_append(GTK_BOX(sidebar), home);
    gtk_box_append(GTK_BOX(sidebar), apps);
    gtk_box_append(GTK_BOX(header), heading);
    host->status_label = gtk_label_new("Ready");
    gtk_widget_add_css_class(host->status_label, "dim-label");
    gtk_box_append(GTK_BOX(header), host->status_label);
    host->content = gtk_box_new(GTK_ORIENTATION_VERTICAL, 18);
    gtk_widget_set_margin_top(host->content, 12);
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scroller), host->content);
    gtk_box_append(GTK_BOX(main), header);
    gtk_box_append(GTK_BOX(main), scroller);
    gtk_box_append(GTK_BOX(root), sidebar);
    gtk_box_append(GTK_BOX(root), main);
    gtk_window_set_child(GTK_WINDOW(host->window), root);

    g_object_set_data(G_OBJECT(home), "page", "home");
    g_object_set_data(G_OBJECT(apps), "page", "apps");
    g_signal_connect(home, "clicked", G_CALLBACK(show_page), host);
    g_signal_connect(apps, "clicked", G_CALLBACK(show_page), host);

    GtkCssProvider *provider = gtk_css_provider_new();
    gtk_css_provider_load_from_data(provider,
        "window { background: #171719; color: #f5f5f5; }"
        ".redro-sidebar { background: #202023; }"
        ".redro-card { background: #252529; border-radius: 12px; }"
        "button { min-height: 38px; }"
        "button:hover { background: #8f151d; }"
        "label.title-1 { color: #f04452; }",
        -1);
    gtk_style_context_add_provider_for_display(
        gdk_display_get_default(), GTK_STYLE_PROVIDER(provider),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    g_object_unref(provider);

    show_dashboard(host);
    gtk_window_present(GTK_WINDOW(host->window));
}

int main(int argc, char **argv) {
    RedroHost host = {0};
    host.application = gtk_application_new(
        "org.redro.desktop", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(host.application, "activate", G_CALLBACK(on_activate), &host);
    int status = g_application_run(G_APPLICATION(host.application), argc, argv);
    if (host.applications != NULL) {
        g_ptr_array_unref(host.applications);
    }
    g_object_unref(host.application);
    return status;
}
