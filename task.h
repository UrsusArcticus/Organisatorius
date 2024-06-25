#pragma once

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define KALENDARIUS_TYPE_TASK kalendarius_task_get_type()
G_DECLARE_FINAL_TYPE (KalendariusTask, kalendarius_task, KALENDARIUS, TASK, GObject)

KalendariusTask* kalendarius_task_new(void);
char* kalendarius_task_get_name (KalendariusTask*);
char* kalendarius_task_get_description (KalendariusTask*);
int kalendarius_task_get_status (KalendariusTask*);
void kalendarius_task_set_name (KalendariusTask*, char*);
void kalendarius_task_set_description (KalendariusTask*, char*);
void kalendarius_task_set_status (KalendariusTask*, int);

G_END_DECLS