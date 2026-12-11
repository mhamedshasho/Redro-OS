#include "app_catalog.h"

#include <glib.h>
#include <string.h>

static void test_valid_identifiers(void) {
    const gchar *valid[] = {
        "org.example.Editor.desktop",
        "redro.desktop",
        "app_2+beta.desktop",
        "a.desktop",
        NULL
    };
    for (gsize i = 0; valid[i] != NULL; ++i) {
        g_assert_true(redro_app_catalog_is_valid_desktop_id(valid[i]));
    }
}

static void test_invalid_identifiers(void) {
    const gchar *invalid[] = {
        NULL,
        "",
        ".desktop",
        "..desktop",
        "org.example.Editor",
        "org/example.desktop",
        "org example.desktop",
        "org.exämple.desktop",
        "org;example.desktop",
        "org.example.desktop/..",
        NULL
    };
    for (gsize i = 0; i < G_N_ELEMENTS(invalid) - 1; ++i) {
        g_assert_false(redro_app_catalog_is_valid_desktop_id(invalid[i]));
    }
}

static void test_identifier_length_limit(void) {
    gchar valid[256];
    memset(valid, 'a', 247);
    memcpy(valid + 247, ".desktop", 9);
    g_assert_true(redro_app_catalog_is_valid_desktop_id(valid));

    gchar invalid[257];
    memset(invalid, 'a', 248);
    memcpy(invalid + 248, ".desktop", 9);
    g_assert_false(redro_app_catalog_is_valid_desktop_id(invalid));
}

int main(int argc, char **argv) {
    g_test_init(&argc, &argv, NULL);
    g_test_add_func("/app-catalog/desktop-id/valid", test_valid_identifiers);
    g_test_add_func("/app-catalog/desktop-id/invalid", test_invalid_identifiers);
    g_test_add_func("/app-catalog/desktop-id/length", test_identifier_length_limit);
    return g_test_run();
}
