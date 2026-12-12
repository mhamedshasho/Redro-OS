#include "app_catalog.h"

#include <string.h>

static gboolean is_valid_desktop_id(const gchar *desktop_id) {
    if (desktop_id == NULL) {
        return FALSE;
    }

    gsize length = strlen(desktop_id);
    if (length <= strlen(".desktop") || length > 255 ||
        !g_str_has_suffix(desktop_id, ".desktop")) {
        return FALSE;
    }

    for (gsize i = 0; i < length; i++) {
        guchar character = (guchar)desktop_id[i];
        if (!(g_ascii_isalnum(character) || character == '.' ||
              character == '_' || character == '+' || character == '-')) {
            return FALSE;
        }
    }

    return TRUE;
}

static gint compare_app_info(gconstpointer left, gconstpointer right) {
    const RedroAppInfo *a = *(RedroAppInfo * const *)left;
    const RedroAppInfo *b = *(RedroAppInfo * const *)right;
    return g_utf8_collate(a->name, b->name);
}

static gchar *get_icon_name(GAppInfo *app_info) {
    GIcon *icon = g_app_info_get_icon(app_info);
    if (icon == NULL) {
        return NULL;
    }

    if (G_IS_THEMED_ICON(icon)) {
        const gchar * const *names = g_themed_icon_get_names(G_THEMED_ICON(icon));
        return names != NULL && names[0] != NULL ? g_strdup(names[0]) : NULL;
    }

    if (G_IS_FILE_ICON(icon)) {
        GFile *file = g_file_icon_get_file(G_FILE_ICON(icon));
        if (file != NULL) {
            gchar *path = g_file_get_path(file);
            g_object_unref(file);
            if (path != NULL) return path;
        }
    }

    return g_icon_to_string(icon);
}

GPtrArray *redro_app_catalog_list(void) {
    GList *installed = g_app_info_get_all();
    GPtrArray *applications = g_ptr_array_new_with_free_func(
        (GDestroyNotify)redro_app_info_free);

    for (GList *item = installed; item != NULL; item = item->next) {
        GAppInfo *app_info = G_APP_INFO(item->data);
        const gchar *desktop_id = g_app_info_get_id(app_info);

        if (!g_app_info_should_show(app_info) ||
            !is_valid_desktop_id(desktop_id)) {
            continue;
        }

        RedroAppInfo *entry = g_new0(RedroAppInfo, 1);
        entry->desktop_id = g_strdup(desktop_id);
        entry->name = g_strdup(g_app_info_get_display_name(app_info));
        entry->icon = get_icon_name(app_info);

        if (entry->name != NULL && entry->name[0] != '\0') {
            g_ptr_array_add(applications, entry);
        } else {
            redro_app_info_free(entry);
        }
    }

    g_list_free_full(installed, g_object_unref);
    g_ptr_array_sort(applications, compare_app_info);
    return applications;
}

gboolean redro_app_catalog_launch(const gchar *desktop_id, GError **error) {
    if (!is_valid_desktop_id(desktop_id)) {
        g_set_error_literal(error, G_IO_ERROR, G_IO_ERROR_INVALID_ARGUMENT,
                            "Invalid desktop application identifier");
        return FALSE;
    }

    GList *installed = g_app_info_get_all();
    gboolean launched = FALSE;

    for (GList *item = installed; item != NULL; item = item->next) {
        GAppInfo *app_info = G_APP_INFO(item->data);
        const gchar *candidate = g_app_info_get_id(app_info);

        if (!g_app_info_should_show(app_info) ||
            g_strcmp0(candidate, desktop_id) != 0) {
            continue;
        }

        launched = g_app_info_launch(app_info, NULL, NULL, error);
        break;
    }

    g_list_free_full(installed, g_object_unref);

    if (!launched && error != NULL && *error == NULL) {
        g_set_error_literal(error, G_IO_ERROR, G_IO_ERROR_NOT_FOUND,
                            "Application is not available");
    }

    return launched;
}

void redro_app_info_free(RedroAppInfo *entry) {
    if (entry == NULL) {
        return;
    }

    g_free(entry->desktop_id);
    g_free(entry->name);
    g_free(entry->icon);
    g_free(entry);
}
