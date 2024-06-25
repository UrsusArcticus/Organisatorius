#include "project.h"

struct _KalendariusProject {
  GObject parent_instance;
  char* title;
  GListStore* databases;
};

G_DEFINE_TYPE (KalendariusProject, kalendarius_project, G_TYPE_OBJECT)

static void kalendarius_project_init(KalendariusProject *self) {}

static void kalendarius_project_class_init(KalendariusProjectClass *klass) {}

KalendariusProject* kalendarius_project_new(void) {
	return g_object_new (KALENDARIUS_TYPE_PROJECT, NULL);
}