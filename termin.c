#include "termin.h"
#include <stdio.h>
#include "tools.h"

struct _OrganisatoriusTermin {
	GObject parent_instance;
	GDateTime* time;
  int dauer;
  char* betreff;
  char* info;
  gboolean mehrtaegig;
  int tage;
};

G_DEFINE_TYPE (OrganisatoriusTermin, organisatorius_termin, G_TYPE_OBJECT)

static void organisatorius_termin_init(OrganisatoriusTermin *self) {
  self->mehrtaegig = false;
  self->tage = 1;
  self->dauer = 60;
}

static void organisatorius_termin_class_init(OrganisatoriusTerminClass *klass) {}

OrganisatoriusTermin* organisatorius_termin_new(void) {
	return g_object_new (ORGANISATORIUS_TYPE_TERMIN, NULL);
}

GDateTime* organisatorius_termin_get_time(OrganisatoriusTermin* self) {
  return self->time;
}

void organisatorius_termin_set_time(OrganisatoriusTermin* self, GDateTime* time) {
	self->time = time;
}

float organisatorius_termin_get_dauer(OrganisatoriusTermin* self) {
  return self->dauer;
}

void organisatorius_termin_set_dauer(OrganisatoriusTermin* self, int dauer) {
	self->dauer = dauer;
}

char* organisatorius_termin_get_betreff(OrganisatoriusTermin* self) {
  return self->betreff;
}

void organisatorius_termin_set_betreff(OrganisatoriusTermin* self, char* betreff) {
	self->betreff = betreff;
}

void organisatorius_termin_set_info(OrganisatoriusTermin* self, char* info) {
	self->info = info;
}

char* organisatorius_termin_get_info(OrganisatoriusTermin* self)  {
  return self->info;
}

void organisatorius_termin_set_mehrtaegig(OrganisatoriusTermin* self, gboolean mehrtaegig) {
  self->mehrtaegig = mehrtaegig;
}

gboolean organisatorius_termin_get_mehrtaegig(OrganisatoriusTermin* self) {
  return self->mehrtaegig;
}

void organisatorius_termin_set_tage(OrganisatoriusTermin* self, int tage) {
  self->tage = tage;
}

int organisatorius_termin_get_tage(OrganisatoriusTermin* self) {
  return self->tage;
}

gchar* organisatorius_termin_get_uhrzeit_as_string(OrganisatoriusTermin* self) {
  return g_strdup_printf("%i:%i", g_date_time_get_hour(self->time), g_date_time_get_minute(self->time));
}

char* organisatorius_termin_get_dauer_as_string(OrganisatoriusTermin* self) {
  char* sdauer;
  int s, m;
  if ( self->mehrtaegig ) {
    sdauer = malloc(organisatorius_calc_digits(self->tage) + 6);
    sprintf(sdauer, "%i Tage", self->tage);
    return sdauer;
  } else {
    if ( self->dauer == 60 ) {
      return "1 Stunde";
    }
    if ( self->dauer == 1 ) {
      return "1 Minute";
    }
    if ( self->dauer <= 0 ) {
      return "unbekannt";
    }
    if ( self->dauer < 60 ) {
      sdauer = malloc(organisatorius_calc_digits(self->dauer) + 9);
      sprintf(sdauer, "%i Minuten", self->dauer);
      return sdauer;
    }
    if ( self->dauer % 60 == 0 ) {
      s = self->dauer / 60;
      sdauer = malloc(organisatorius_calc_digits(s) + 9);
      sprintf(sdauer, "%i Stunden", s);
      return sdauer;
    }
    if ( self->dauer > 60 && self->dauer < 120 ) {
      m = self->dauer % 60;
      sdauer = malloc(organisatorius_calc_digits(s) + organisatorius_calc_digits(m) + 17);
      sprintf(sdauer, "1 Stunde %i Minuten", m);
      return sdauer;
    }
    s = self->dauer / 60;
    m = self->dauer % 60;
    sdauer = malloc(organisatorius_calc_digits(s) + organisatorius_calc_digits(m) + 18);
    sprintf(sdauer, "%i Stunden %i Minuten", s, m);
    return sdauer;
  }
}
