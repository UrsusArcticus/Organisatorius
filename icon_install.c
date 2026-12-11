#include "icon_install.h"

#include <gio/gio.h>
#include <errno.h>
#include <glib/gstdio.h>

static gboolean ensure_user_directory(const gchar *path) {
  if (g_mkdir_with_parents(path, 0755) == 0) {
    return TRUE;
  }

  g_warning("Could not create directory %s: %s", path, g_strerror(errno));
  return FALSE;
}

static gchar *quote_desktop_exec(const gchar *path) {
  GString *quoted = g_string_new("\"");

  for (const gchar *p = path; *p != '\0'; p++) {
    if (*p == '\\' || *p == '"' || *p == '$' || *p == '`') {
      g_string_append_c(quoted, '\\');
    }
    if (*p == '%') {
      g_string_append(quoted, "%%");
    } else {
      g_string_append_c(quoted, *p);
    }
  }

  g_string_append_c(quoted, '"');
  return g_string_free(quoted, FALSE);
}

void app_icon_install(const gchar *argv0) {
  const gchar *data_dir = g_get_user_data_dir();
  gchar *icon_dir = g_build_filename(data_dir, "icons", "hicolor", "128x128", "apps", NULL);
  gchar *icon_path = g_build_filename(icon_dir, "org.organisatorius.png", NULL);
  gchar *applications_dir = g_build_filename(data_dir, "applications", NULL);
  gchar *desktop_path = g_build_filename(applications_dir, "org.organisatorius.desktop", NULL);

  g_print("Icon path: %s\n", icon_path);

  if (!g_file_test(icon_path, G_FILE_TEST_IS_REGULAR)) {
    if (!ensure_user_directory(icon_dir)) {
      goto out;
    }

    GError *error = NULL;
    GBytes *icon = g_resources_lookup_data(
      "/org/organisatorius/Icons/icon.png",
      G_RESOURCE_LOOKUP_FLAGS_NONE,
      &error);
    if (icon == NULL) {
      g_warning("Could not load the application icon resource: %s",
        error != NULL ? error->message : "unknown error");
      g_clear_error(&error);
      goto out;
    }

    gsize icon_size;
    gconstpointer icon_data = g_bytes_get_data(icon, &icon_size);
    if (!g_file_set_contents(icon_path, icon_data, icon_size, &error)) {
      g_warning("Could not install application icon at %s: %s",
        icon_path, error != NULL ? error->message : "unknown error");
      g_clear_error(&error);
      g_bytes_unref(icon);
      goto out;
    }
    g_bytes_unref(icon);
  }

  if (!g_file_test(desktop_path, G_FILE_TEST_IS_REGULAR)) {
    if (!ensure_user_directory(applications_dir)) {
      goto out;
    }

    gchar *executable = g_find_program_in_path(argv0);
    if (executable == NULL) {
      g_warning("Could not resolve application executable path from %s", argv0);
      goto out;
    }

    gchar *quoted_executable = quote_desktop_exec(executable);
    gchar *desktop_entry = g_strdup_printf(
      "[Desktop Entry]\n"
      "Type=Application\n"
      "Name=Organisatorius\n"
      "Exec=%s\n"
      "Icon=org.organisatorius\n"
      "Terminal=false\n"
      "Categories=Office;\n",
      quoted_executable);

    GError *error = NULL;
    if (!g_file_set_contents(desktop_path, desktop_entry, -1, &error)) {
      g_warning("Could not install application desktop entry at %s: %s",
        desktop_path, error != NULL ? error->message : "unknown error");
      g_clear_error(&error);
    }
    g_free(desktop_entry);
    g_free(quoted_executable);
    g_free(executable);
  }

out:
  g_free(desktop_path);
  g_free(applications_dir);
  g_free(icon_path);
  g_free(icon_dir);
}
