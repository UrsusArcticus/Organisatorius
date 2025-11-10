#pragma once

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define ORGANISATORIUS_TYPE_TASK organisatorius_task_get_type()
G_DECLARE_FINAL_TYPE (OrganisatoriusTask, organisatorius_task, ORGANISATORIUS, TASK, GObject)

OrganisatoriusTask* organisatorius_task_new(void);
char* organisatorius_task_get_name (OrganisatoriusTask*);
char* organisatorius_task_get_description (OrganisatoriusTask*);
int organisatorius_task_get_status (OrganisatoriusTask*);
void organisatorius_task_set_name (OrganisatoriusTask*, char*);
void organisatorius_task_set_description (OrganisatoriusTask*, char*);
void organisatorius_task_set_status (OrganisatoriusTask*, int);
char* organisatorius_task_get_status_as_string(OrganisatoriusTask*);
char* organisatorius_task_get_description_fl(OrganisatoriusTask*);

G_END_DECLS