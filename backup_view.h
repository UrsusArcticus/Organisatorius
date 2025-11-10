#pragma once

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define BACKUP_TYPE_VIEW backup_view_get_type()
G_DECLARE_FINAL_TYPE(BackupView, backup_view, BACKUP, VIEW, GtkBox)

GtkWidget* backup_view_new(GtkWindow*);

GListStore* backup_view_get_list_store(BackupView*);


G_END_DECLS