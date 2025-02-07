#pragma once

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define TASK_TYPE_VIEW task_view_get_type()
G_DECLARE_FINAL_TYPE(TaskView, task_view, TASK, VIEW, GtkBox)

GtkWidget* task_view_new();

GListStore* task_view_get_list_store(TaskView*);

G_END_DECLS