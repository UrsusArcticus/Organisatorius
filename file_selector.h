#pragma once

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define FILE_TYPE_SELECTOR file_selector_get_type()
G_DECLARE_FINAL_TYPE (FileSelector, file_selector, FILE, SELECTOR, GtkBox)

GtkWidget* file_selector_new(gboolean select_folder);

G_END_DECLS