#pragma once

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define KALENDARIUS_TYPE_CALENDAR kalendarius_calendar_get_type()
G_DECLARE_FINAL_TYPE(KalendariusCalendar, kalendarius_calendar, KALENDARIUS, CALENDAR, GtkBox)

GtkWidget* kalendarius_calendar_new();

GDate* kalendarius_calendar_get_date(KalendariusCalendar*);

G_END_DECLS