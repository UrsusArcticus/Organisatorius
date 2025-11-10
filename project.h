#pragma once

#include <gtk/gtk.h>
#include <time.h>

G_BEGIN_DECLS

/* Type declaration */

#define ORGANISATORIUS_TYPE_PROJECT organisatorius_project_get_type()
G_DECLARE_FINAL_TYPE (OrganisatoriusProject, organisatorius_project, ORGANISATORIUS, PROJECT, GObject)

OrganisatoriusProject* organisatorius_project_new(void);

char* organisatorius_project_get_name(OrganisatoriusProject*);

void organisatorius_project_set_name(OrganisatoriusProject*, char*);

char* organisatorius_project_get_kategorie(OrganisatoriusProject*);

void organisatorius_project_set_kategorie(OrganisatoriusProject*, char*);

char* organisatorius_project_get_description(OrganisatoriusProject*);

void organisatorius_project_set_description(OrganisatoriusProject*, char*);

char organisatorius_project_get_priority(OrganisatoriusProject*);

void organisatorius_project_set_priority(OrganisatoriusProject*, char);

char* organisatorius_project_get_priority_as_string(OrganisatoriusProject *self);

char organisatorius_project_get_scale(OrganisatoriusProject*);

void organisatorius_project_set_scale(OrganisatoriusProject*, char);

GDate* organisatorius_project_get_creation_date(OrganisatoriusProject*);

void organisatorius_project_set_creation_date(OrganisatoriusProject*, GDate*);

char* organisatorius_project_get_scale_as_string(OrganisatoriusProject*);

G_END_DECLS