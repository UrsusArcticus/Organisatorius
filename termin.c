#include "termin.h"

struct _KalendariusTermin {
	GObject parent_instance;
	GDateTime* time;
  int dauer;
  char* betreff;
  char* info;
  bool mehrtaegig;
  int tage;
};

G_DEFINE_TYPE (KalendariusTermin, kalendarius_termin, G_TYPE_OBJECT)

static void kalendarius_termin_init(KalendariusTermin *self) {}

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

void kalendarius_termin_set_mehrtaetig(KalendariusTermin* self, bool mehrtaegig) {
  self->mehrtaegig = mehrtaegig;
}

bool kalendarius_termin_get_mehrtaetig(KalendariusTermin* self) {
  return self->mehrtaegig;
}

void kalendarius_termin_set_tage(KalendariusTermin* self, int tage) {
  self->tage = tage;
}

bool kalendarius_termin_get_tage(KalendariusTermin* self) {
  return self->tage;
}

struct tm* new_datetime(int year, int month, int day, int hour, int minute) {
  struct tm* t = malloc(sizeof(struct tm));
  t->tm_mday = day;
  t->tm_mon = month - 1;
  t->tm_year = year - 1900;
  t->tm_hour = hour;
  t->tm_min = minute;
  t->tm_sec = 0;
  mktime(t);
  return t;
}