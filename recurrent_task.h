#pragma once

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define KALENDARIUS_TYPE_RECURRENT_TASK kalendarius_recurrent_task_get_type()
G_DECLARE_FINAL_TYPE (KalendariusRecurrentTask, kalendarius_recurrent_task, KALENDARIUS, RECURRENT_TASK, GObject)

KalendariusRecurrentTask* kalendarius_recurrent_task_new(void);
char* kalendarius_recurrent_task_get_name(KalendariusRecurrentTask*);
void kalendarius_recurrent_task_set_name(KalendariusRecurrentTask*, char*);
void kalendarius_recurrent_task_set_description(KalendariusRecurrentTask*, char*);

G_END_DECLS