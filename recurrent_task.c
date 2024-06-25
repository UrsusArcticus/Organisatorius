#include "recurrent_task.h"

struct _KalendariusRecurrentTask {
	GObject parent_instance;
	char* name;
	char* description;
	int active;
	int type;
	int days;
	short day_of_month;
};

G_DEFINE_TYPE (KalendariusRecurrentTask, kalendarius_recurrent_task, G_TYPE_OBJECT)

static void kalendarius_recurrent_task_init(KalendariusRecurrentTask *self) {}

static void kalendarius_recurrent_task_class_init(KalendariusRecurrentTaskClass *klass) {}

KalendariusRecurrentTask* kalendarius_recurrent_task_new(void) {
	return g_object_new (KALENDARIUS_TYPE_RECURRENT_TASK, NULL);
}

char* kalendarius_recurrent_task_get_name(KalendariusRecurrentTask* task) {
	return task->name;
}

void kalendarius_recurrent_task_set_name(KalendariusRecurrentTask* task, char* name) {
	task->name = name;
}

void kalendarius_recurrent_task_set_description(KalendariusRecurrentTask* task, char* description) {
	task->description = description;
}

