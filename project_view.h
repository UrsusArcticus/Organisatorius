#pragma once

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define PROJECT_TYPE_VIEW project_view_get_type()
G_DECLARE_FINAL_TYPE(ProjectView, project_view, PROJECT, VIEW, GtkBox)

GtkWidget* project_view_new();

GListStore* project_view_get_list_store(ProjectView *self);

G_END_DECLS