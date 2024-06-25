#pragma once

#include <gtk/gtk.h>
// #include <time.h>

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

void kalendarius_termin_set_mehrtaetig(KalendariusTermin* self, bool mehrtaegig);

bool kalendarius_termin_get_mehrtaetig(KalendariusTermin* self);

void kalendarius_termin_set_tage(KalendariusTermin* self, int tage);

bool kalendarius_termin_get_tage(KalendariusTermin* self);

G_END_DECLS

struct tm* new_datetime(int year, int month, int day, int hour, int minute);