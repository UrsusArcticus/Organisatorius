#pragma once

#include <gtk/gtk.h>

G_BEGIN_DECLS

/* Type declaration */

#define KALENDARIUS_TYPE_TERMIN kalendarius_termin_get_type()
G_DECLARE_FINAL_TYPE (KalendariusTermin, kalendarius_termin, KALENDARIUS, TERMIN, GObject)

KalendariusTermin* kalendarius_termin_new(void);

GDateTime* kalendarius_termin_get_time(KalendariusTermin*);

void kalendarius_termin_set_time(KalendariusTermin*, GDateTime*);

float kalendarius_termin_get_dauer(KalendariusTermin* self);

void kalendarius_termin_set_dauer(KalendariusTermin* self, int);

char* kalendarius_termin_get_betreff(KalendariusTermin*);

void kalendarius_termin_set_betreff(KalendariusTermin*, char*);

char* kalendarius_termin_get_info(KalendariusTermin*);

void kalendarius_termin_set_info(KalendariusTermin*, char*);

void kalendarius_termin_set_mehrtaegig(KalendariusTermin* self, gboolean mehrtaegig);

gboolean kalendarius_termin_get_mehrtaegig(KalendariusTermin* self);

void kalendarius_termin_set_tage(KalendariusTermin* self, int tage);

int kalendarius_termin_get_tage(KalendariusTermin* self);

gchar* kalendarius_termin_get_uhrzeit_as_string(KalendariusTermin* self);

char* kalendarius_termin_get_dauer_as_string(KalendariusTermin* self);

G_END_DECLS
