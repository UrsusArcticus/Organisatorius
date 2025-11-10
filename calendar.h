#pragma once

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define ORGANISATORIUS_TYPE_CALENDAR organisatorius_calendar_get_type()
G_DECLARE_FINAL_TYPE(OrganisatoriusCalendar, organisatorius_calendar, ORGANISATORIUS, CALENDAR, GtkBox)

GtkWidget* organisatorius_calendar_new();

GDate* organisatorius_calendar_get_date(OrganisatoriusCalendar*);

G_END_DECLS