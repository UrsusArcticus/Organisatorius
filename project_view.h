#pragma once

#include "project.h"

G_BEGIN_DECLS

#define PROJECT_TYPE_VIEW project_view_get_type()
G_DECLARE_FINAL_TYPE(ProjectView, project_view, PROJECT, VIEW, GtkBox)

GtkWidget* project_view_new(GtkWindow*);

GListStore* project_view_get_list_store(ProjectView *self);

gboolean project_view_is_modified(ProjectView *self);

void project_view_reset_modified(ProjectView *self);

void project_view_projects_add(ProjectView*, OrganisatoriusProject*);

G_END_DECLS