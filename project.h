#pragma once

#include <gtk/gtk.h>
#include <time.h>

G_BEGIN_DECLS

/* Type declaration */

#define KALENDARIUS_TYPE_PROJECT kalendarius_project_get_type()
G_DECLARE_FINAL_TYPE (KalendariusProject, kalendarius_project, KALENDARIUS, PROJECT, GObject)

KalendariusProject* kalendarius_project_new(void);

char* kalendarius_project_get_name(KalendariusProject*);

void kalendarius_project_set_name(KalendariusProject*, char*);

char* kalendarius_project_get_description(KalendariusProject*);

void kalendarius_project_set_description(KalendariusProject*, char*);

char kalendarius_project_get_priority(KalendariusProject*);

void kalendarius_project_set_priority(KalendariusProject*, char);

char* kalendarius_project_get_priority_as_string(KalendariusProject *self);

char kalendarius_project_get_scale(KalendariusProject*);

void kalendarius_project_set_scale(KalendariusProject*, char);

GDate* kalendarius_project_get_creation_date(KalendariusProject*);

void kalendarius_project_set_creation_date(KalendariusProject*, GDate*);

char* kalendarius_project_get_scale_as_string(KalendariusProject*);

G_END_DECLS