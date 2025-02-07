#include "project.h"

struct _KalendariusProject {
  GObject parent_instance;
  char* name;
  char* description;
  char priority;
  char scale;
  GDate *creation_date;
  GListStore* databases;
};

G_DEFINE_TYPE (KalendariusProject, kalendarius_project, G_TYPE_OBJECT)

static void kalendarius_project_init(KalendariusProject *self) {}

static void kalendarius_project_class_init(KalendariusProjectClass *klass) {}

KalendariusProject* kalendarius_project_new(void) {
	return g_object_new (KALENDARIUS_TYPE_PROJECT, NULL);
}

char* kalendarius_project_get_name(KalendariusProject *self) {
  return self->name;
}

void kalendarius_project_set_name(KalendariusProject *self, char* name) {
  self->name = name;
}

char* kalendarius_project_get_description(KalendariusProject *self) {
  return self->description;
}

void kalendarius_project_set_description(KalendariusProject *self, char* description) {
  self->description = description;
}

char kalendarius_project_get_priority(KalendariusProject *self) {
  return self->priority;
}

void kalendarius_project_set_priority(KalendariusProject *self, char priority) {
  self->priority = priority;
}

char* kalendarius_project_get_priority_as_string(KalendariusProject *self) {
  switch(self->priority) {
  case 1:
    return "1 - Hoch";
  case 2:
    return "2 - Mittel";
  case 3:
    return "3 - Gering";
  }
}

char kalendarius_project_get_scale(KalendariusProject *self) {
  return self->scale;
}

void kalendarius_project_set_scale(KalendariusProject *self, char scale) {
  self->scale = scale;
}

GDate* kalendarius_project_get_creation_date(KalendariusProject *self) {
  return self->creation_date;
}

void kalendarius_project_set_creation_date(KalendariusProject *self, GDate *date) {
  self->creation_date = date;
}

char* kalendarius_project_get_scale_as_string(KalendariusProject *self) {
  switch(self->scale) {
  case 1:
    return "1 - Groß";
  case 2:
    return "2 - MIttel";
  case 3:
    return "3 - Klein";
  }
}
