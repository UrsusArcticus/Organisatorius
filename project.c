#include "project.h"

struct _OrganisatoriusProject {
  GObject parent_instance;
  char* name;
  char* kategorie;
  char* description;
  char priority;
  char scale;
  GDate *creation_date;
  GListStore* databases;
};

G_DEFINE_TYPE (OrganisatoriusProject, organisatorius_project, G_TYPE_OBJECT)

static void organisatorius_project_init(OrganisatoriusProject *self) {}

static void organisatorius_project_class_init(OrganisatoriusProjectClass *klass) {}

OrganisatoriusProject* organisatorius_project_new(void) {
	return g_object_new (ORGANISATORIUS_TYPE_PROJECT, NULL);
}

char* organisatorius_project_get_name(OrganisatoriusProject *self) {
  return self->name;
}

void organisatorius_project_set_name(OrganisatoriusProject *self, char* name) {
  self->name = name;
}

char* organisatorius_project_get_kategorie(OrganisatoriusProject *self) {
  return self->kategorie;
}

void organisatorius_project_set_kategorie(OrganisatoriusProject *self, char* kategorie) {
  self->kategorie = kategorie;
}

char* organisatorius_project_get_description(OrganisatoriusProject *self) {
  return self->description;
}

void organisatorius_project_set_description(OrganisatoriusProject *self, char* description) {
  self->description = description;
}

char organisatorius_project_get_priority(OrganisatoriusProject *self) {
  return self->priority;
}

void organisatorius_project_set_priority(OrganisatoriusProject *self, char priority) {
  self->priority = priority;
}

char* organisatorius_project_get_priority_as_string(OrganisatoriusProject *self) {
  switch(self->priority) {
  case 1:
    return "1 - Hoch";
  case 2:
    return "2 - Mittel";
  case 3:
    return "3 - Gering";
  }
}

char organisatorius_project_get_scale(OrganisatoriusProject *self) {
  return self->scale;
}

void organisatorius_project_set_scale(OrganisatoriusProject *self, char scale) {
  self->scale = scale;
}

GDate* organisatorius_project_get_creation_date(OrganisatoriusProject *self) {
  return self->creation_date;
}

void organisatorius_project_set_creation_date(OrganisatoriusProject *self, GDate *date) {
  self->creation_date = date;
}

char* organisatorius_project_get_scale_as_string(OrganisatoriusProject *self) {
  switch(self->scale) {
  case 1:
    return "1 - Groß";
  case 2:
    return "2 - MIttel";
  case 3:
    return "3 - Klein";
  }
}
