#include "task.h"

struct _KalendariusTask {
	GObject parent_instance;
	char* name;
	char* description;
	int status;
};

G_DEFINE_TYPE (KalendariusTask, kalendarius_task, G_TYPE_OBJECT)

static void kalendarius_task_init(KalendariusTask *self) {
	self->status = 0;
}

static void kalendarius_task_class_init(KalendariusTaskClass *klass) {}

KalendariusTask* kalendarius_task_new(void) {
	return g_object_new (KALENDARIUS_TYPE_TASK, NULL);
}

char* kalendarius_task_get_name(KalendariusTask* self) {
	return self->name;
}

char* kalendarius_task_get_description(KalendariusTask* self) {
	return self->description;
}

int kalendarius_task_get_status (KalendariusTask* self) {
	return self->status;
}

void kalendarius_task_set_name(KalendariusTask *self, char* name) {
	self->name = name;
}

void kalendarius_task_set_description(KalendariusTask *self, char* description) {
	self->description = description;
}

void kalendarius_task_set_status (KalendariusTask* self, int status) {
	self->status = status;
}