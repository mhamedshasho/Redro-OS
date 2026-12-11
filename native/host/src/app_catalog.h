#ifndef REDRO_APP_CATALOG_H
#define REDRO_APP_CATALOG_H

#include <gio/gio.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    gchar *desktop_id;
    gchar *name;
    gchar *icon;
} RedroAppInfo;

gboolean redro_app_catalog_is_valid_desktop_id(const gchar *desktop_id);
GPtrArray *redro_app_catalog_list(void);
gboolean redro_app_catalog_launch(const gchar *desktop_id, GError **error);
void redro_app_info_free(RedroAppInfo *entry);

#ifdef __cplusplus
}
#endif

#endif
