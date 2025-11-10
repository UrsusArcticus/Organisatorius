#include "calendar.h"
#include <stdio.h>
#include <stdlib.h>

struct _OrganisatoriusCalendar {
	GtkBox parent_instance;

	GtkDropDown *day;
	GtkDropDown *month;
	GtkDropDown *year;
	GtkStringList *days;
	GtkStringList *years;
};

G_DEFINE_TYPE(OrganisatoriusCalendar, organisatorius_calendar, GTK_TYPE_BOX)

static void kalenderius_calendar_dispose (GObject *object) {
	G_OBJECT_CLASS(organisatorius_calendar_parent_class)->dispose (object);
}

static void organisatorius_calendar_finalize(GObject *object) {
	G_OBJECT_CLASS(organisatorius_calendar_parent_class)->finalize(object);
}

static void organisatorius_calendar_class_init(OrganisatoriusCalendarClass *klass) {
	GObjectClass *object_class = G_OBJECT_CLASS(klass);
  GtkWidgetClass *widget_class = GTK_WIDGET_CLASS(klass);

  object_class->dispose = kalenderius_calendar_dispose;
  object_class->finalize = organisatorius_calendar_finalize;
}

static void set_days(OrganisatoriusCalendar *self, int month) {
	int end_day = (month == 1 || month == 3 || month == 5 || month == 7 || month == 8 || month == 10 || month == 12)
		? 31 : month == 2 ? 28 : 30;
	for (int d = 1; d <= end_day; d++) {
		char buffer[3];
		sprintf(buffer, "%d", d);
		gtk_string_list_append(self->days, buffer);
	}
}

static void set_years(OrganisatoriusCalendar *self, int start_year) {
	for (int y = start_year; y <= start_year+10; y++) {
		char buffer[5];
		sprintf(buffer, "%d", y);
		gtk_string_list_append(self->years, buffer);
	}
}

static void organisatorius_calendar_init(OrganisatoriusCalendar *instance) {

  instance->days = gtk_string_list_new(NULL);
	instance->day = GTK_DROP_DOWN(gtk_drop_down_new(G_LIST_MODEL(instance->days), NULL));
	instance->years = gtk_string_list_new(NULL);
	instance->year = GTK_DROP_DOWN(gtk_drop_down_new(G_LIST_MODEL(instance->years), NULL));

	GtkBox *box = GTK_BOX(instance);
	gtk_box_append(box, GTK_WIDGET(instance->day));
	const char* months[] = {"Januar", "Februar", "März", "April", "Mai", "Juni", "Juli", "August", "September", "Oktober", "November", "Dezember", NULL};
	instance->month =  GTK_DROP_DOWN(gtk_drop_down_new_from_strings(months));
	gtk_box_append(box, GTK_WIDGET(instance->month));
	gtk_box_append(box, GTK_WIDGET(instance->year));

	GDateTime *t = g_date_time_new_now_local();
	gint day = g_date_time_get_day_of_month(t);
	gint month = g_date_time_get_month(t);
	gint year = g_date_time_get_year(t);
	set_days(instance, month);
	set_years(instance, year);
	gtk_drop_down_set_selected(instance->day, day - 1);
	gtk_drop_down_set_selected(instance->month, month - 1);
	gtk_drop_down_set_selected(instance->year, 0);
	g_date_time_unref(t);
}


GtkWidget* organisatorius_calendar_new() {
  return g_object_new(ORGANISATORIUS_TYPE_CALENDAR, NULL);
}


GDate* organisatorius_calendar_get_date(OrganisatoriusCalendar *self) {
	GDate *date = g_date_new();
	guint d = gtk_drop_down_get_selected(self->day);
	g_date_set_day(date, d + 1);
	guint m = gtk_drop_down_get_selected(self->month);
  g_date_set_month(date, m + 1);
  GtkStringObject *y = GTK_STRING_OBJECT(gtk_drop_down_get_selected_item(self->year));
  g_date_set_year(date, atoi(gtk_string_object_get_string(y)));
  return date;
}


