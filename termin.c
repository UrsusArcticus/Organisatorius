#include "termin.h"
#include <stdio.h>
#include "tools.h"

struct _KalendariusTermin {
	GObject parent_instance;
	GDateTime* time;
  int dauer;
  char* betreff;
  char* info;
  gboolean mehrtaegig;
  int tage;
};

G_DEFINE_TYPE (KalendariusTermin, kalendarius_termin, G_TYPE_OBJECT)

static void kalendarius_termin_init(KalendariusTermin *self) {
  self->mehrtaegig = false;
  self->tage = 1;
  self->dauer = 60;
}

static void kalendarius_termin_class_init(KalendariusTerminClass *klass) {}

KalendariusTermin* kalendarius_termin_new(void) {
	return g_object_new (KALENDARIUS_TYPE_TERMIN, NULL);
}

GDateTime* kalendarius_termin_get_time(KalendariusTermin* self) {
  return self->time;
}

void kalendarius_termin_set_time(KalendariusTermin* self, GDateTime* time) {
	self->time = time;
}

float kalendarius_termin_get_dauer(KalendariusTermin* self) {
  return self->dauer;
}

void kalendarius_termin_set_dauer(KalendariusTermin* self, int dauer) {
	self->dauer = dauer;
}

char* kalendarius_termin_get_betreff(KalendariusTermin* self) {
  return self->betreff;
}

void kalendarius_termin_set_betreff(KalendariusTermin* self, char* betreff) {
	self->betreff = betreff;
}

void kalendarius_termin_set_info(KalendariusTermin* self, char* info) {
	self->info = info;
}

char* kalendarius_termin_get_info(KalendariusTermin* self)  {
  return self->info;
}

void kalendarius_termin_set_mehrtaegig(KalendariusTermin* self, gboolean mehrtaegig) {
  self->mehrtaegig = mehrtaegig;
}

gboolean kalendarius_termin_get_mehrtaegig(KalendariusTermin* self) {
  return self->mehrtaegig;
}

void kalendarius_termin_set_tage(KalendariusTermin* self, int tage) {
  self->tage = tage;
}

int kalendarius_termin_get_tage(KalendariusTermin* self) {
  return self->tage;
}

gchar* kalendarius_termin_get_uhrzeit_as_string(KalendariusTermin* self) {
  return g_strdup_printf("%i:%i", g_date_time_get_hour(self->time), g_date_time_get_minute(self->time));
}

char* kalendarius_termin_get_dauer_as_string(KalendariusTermin* self) {
  char* sdauer;
  int s, m;
  if ( self->mehrtaegig ) {
    sdauer = malloc(kalendarius_calc_digits(self->tage) + 6);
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
      sdauer = malloc(kalendarius_calc_digits(self->dauer) + 9);
      sprintf(sdauer, "%i Minuten", self->dauer);
      return sdauer;
    }
    if ( self->dauer % 60 == 0 ) {
      s = self->dauer / 60;
      sdauer = malloc(kalendarius_calc_digits(s) + 9);
      sprintf(sdauer, "%i Stunden", s);
      return sdauer;
    }
    if ( self->dauer > 60 && self->dauer < 120 ) {
      m = self->dauer % 60;
      sdauer = malloc(kalendarius_calc_digits(s) + kalendarius_calc_digits(m) + 17);
      sprintf(sdauer, "1 Stunde %i Minuten", m);
      return sdauer;
    }
    s = self->dauer / 60;
    m = self->dauer % 60;
    sdauer = malloc(kalendarius_calc_digits(s) + kalendarius_calc_digits(m) + 18);
    sprintf(sdauer, "%i Stunden %i Minuten", s, m);
    return sdauer;
  }
}
