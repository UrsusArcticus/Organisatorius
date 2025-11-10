#pragma once

#include <gtk/gtk.h>

G_BEGIN_DECLS

/* Type declaration */

#define ORGANISATORIUS_TYPE_TERMIN organisatorius_termin_get_type()
G_DECLARE_FINAL_TYPE (OrganisatoriusTermin, organisatorius_termin, ORGANISATORIUS, TERMIN, GObject)

OrganisatoriusTermin* organisatorius_termin_new(void);

GDateTime* organisatorius_termin_get_time(OrganisatoriusTermin*);

void organisatorius_termin_set_time(OrganisatoriusTermin*, GDateTime*);

float organisatorius_termin_get_dauer(OrganisatoriusTermin* self);

void organisatorius_termin_set_dauer(OrganisatoriusTermin* self, int);

char* organisatorius_termin_get_betreff(OrganisatoriusTermin*);

void organisatorius_termin_set_betreff(OrganisatoriusTermin*, char*);

char* organisatorius_termin_get_info(OrganisatoriusTermin*);

void organisatorius_termin_set_info(OrganisatoriusTermin*, char*);

void organisatorius_termin_set_mehrtaegig(OrganisatoriusTermin* self, gboolean mehrtaegig);

gboolean organisatorius_termin_get_mehrtaegig(OrganisatoriusTermin* self);

void organisatorius_termin_set_tage(OrganisatoriusTermin* self, int tage);

int organisatorius_termin_get_tage(OrganisatoriusTermin* self);

gchar* organisatorius_termin_get_uhrzeit_as_string(OrganisatoriusTermin* self);

char* organisatorius_termin_get_dauer_as_string(OrganisatoriusTermin* self);

G_END_DECLS
