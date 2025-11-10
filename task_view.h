#pragma once

#include "task.h"

G_BEGIN_DECLS

#define TASK_TYPE_VIEW task_view_get_type()
G_DECLARE_FINAL_TYPE(TaskView, task_view, TASK, VIEW, GtkBox)

GtkWidget* task_view_new(GtkWindow*);

GListStore* task_view_get_list_store(TaskView*);

gboolean task_view_is_modified(TaskView*);

void task_view_reset_modified(TaskView*);

void task_view_set_modified_true(TaskView*);

void task_view_tasks_add(TaskView*, OrganisatoriusTask*);

G_END_DECLS