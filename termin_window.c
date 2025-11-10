#include "termin_window.h"
#include "tools.h"
#include "calendar.h"

GtkWidget *termin_window;
GtkWidget *termin_title_widget;
GtkWidget *calendar;
GtkWidget* dauer;
GtkWidget* uhr_stunde;
GtkWidget* uhr_minute;
GtkWidget* cb_mehrtaegig;
GtkWidget* anzahl_tage;
GtkWidget* termin_description_view;


GDateTime* create_termin_datetime(GDate* date, int hour, int minute) {
  int year = g_date_get_year(date);
  int month =  g_date_get_month(date);
  int day = g_date_get_day(date);
  return g_date_time_new_local(year, month, day, hour, minute, 0);
}

static void ok_click(GtkButton *button, gpointer* view) {
  gtk_window_close (GTK_WINDOW (termin_window));
  gtk_window_destroy (GTK_WINDOW (termin_window));
  kalender_view_termin_add(KALENDER_VIEW(view), get_termin());
}

static void mehrtaegig_toggled() {
  gtk_widget_set_sensitive(anzahl_tage, gtk_check_button_get_active(GTK_CHECK_BUTTON(cb_mehrtaegig)));
}

void show_new_termin_window(KalenderView *termine) {
  GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
  termin_window = gtk_window_new();
  gtk_window_set_title(GTK_WINDOW(termin_window), "Neuer Termin");

  termin_title_widget = gtk_entry_new();
  calendar = organisatorius_calendar_new();
  termin_description_view = gtk_text_view_new();
  gtk_box_append(GTK_BOX(box), gtk_label_new("Titel"));
  gtk_box_append(GTK_BOX(box), termin_title_widget);
  gtk_box_append(GTK_BOX(box), gtk_label_new("Datum"));
  gtk_box_append(GTK_BOX(box), calendar);
  GtkWidget* uhr_grid = gtk_grid_new();
  gtk_grid_insert_column(GTK_GRID(uhr_grid), 0);
  gtk_grid_insert_column(GTK_GRID(uhr_grid), 0);
  gtk_grid_insert_row(GTK_GRID(uhr_grid), 0);
  GtkAdjustment* ad_uhr_stunde = gtk_adjustment_new (8, 1, 23, 1, 1, 1);
  GtkAdjustment* ad_uhr_minute = gtk_adjustment_new (0, 0, 59, 1, 1, 1);
  uhr_stunde = gtk_spin_button_new(ad_uhr_stunde, 1, 0);
  uhr_minute = gtk_spin_button_new(ad_uhr_minute, 1, 0);
  gtk_grid_attach(GTK_GRID(uhr_grid), uhr_stunde, 0, 0, 1, 1);
  gtk_grid_attach(GTK_GRID(uhr_grid), uhr_minute, 1, 0, 1, 1);
  gtk_widget_set_halign(uhr_grid, GTK_ALIGN_CENTER);
  gtk_box_append(GTK_BOX(box), gtk_label_new("Uhrzeit"));
  gtk_box_append(GTK_BOX(box), uhr_grid);
  GtkAdjustment* adDauer = gtk_adjustment_new (60, 10, 1440, 10, 1, 1);
  dauer = gtk_spin_button_new(adDauer, 1, 0);
  gtk_box_append(GTK_BOX(box), gtk_label_new("Dauer (in Minuten)"));
  gtk_box_append(GTK_BOX(box), dauer);
  cb_mehrtaegig = gtk_check_button_new_with_label("Mehrtägig");
  g_signal_connect(cb_mehrtaegig, "toggled", G_CALLBACK(mehrtaegig_toggled), NULL);
  gtk_box_append(GTK_BOX(box), cb_mehrtaegig);
  GtkAdjustment* ad_tage = gtk_adjustment_new (1, 1, 30, 1, 1, 1);
  anzahl_tage = gtk_spin_button_new(ad_tage, 1, 0);
  gtk_widget_set_sensitive(anzahl_tage, FALSE);
  gtk_box_append(GTK_BOX(box), anzahl_tage);
  gtk_box_append(GTK_BOX(box), gtk_label_new("Beschreibung"));
  gtk_box_append(GTK_BOX(box), termin_description_view);
  GtkWidget *button_ok = gtk_button_new();
  gtk_button_set_label(GTK_BUTTON (button_ok), "OK");
  gtk_box_append(GTK_BOX(box), button_ok);
  g_signal_connect(button_ok, "clicked", G_CALLBACK(ok_click), termine);
  gtk_window_set_default_size (GTK_WINDOW (termin_window), 500, 400);
  gtk_window_set_child(GTK_WINDOW(termin_window), box);
  gtk_window_present(GTK_WINDOW (termin_window));
}

OrganisatoriusTermin* get_termin() {
	OrganisatoriusTermin* t = organisatorius_termin_new();

  GtkEntryBuffer* title_buffer = gtk_entry_get_buffer(GTK_ENTRY (termin_title_widget));
  const char* title_buffer_text = gtk_entry_buffer_get_text(title_buffer);
  char* title = organisatorius_copy_string ((char*)title_buffer_text);

  GDate *date = organisatorius_calendar_get_date(ORGANISATORIUS_CALENDAR(calendar));
  int stunde = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(uhr_stunde));
  int minute = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(uhr_minute));
  GDateTime *date_time = create_termin_datetime(date, stunde, minute);

  GtkTextBuffer *desc_buffer = gtk_text_view_get_buffer (GTK_TEXT_VIEW (termin_description_view));
  GtkTextIter start, end;
  gtk_text_buffer_get_bounds (desc_buffer, &start, &end);
  char* description = gtk_text_buffer_get_text (desc_buffer, &start, &end, TRUE);

  organisatorius_termin_set_betreff(t, title);
  organisatorius_termin_set_time(t, date_time);
  organisatorius_termin_set_info(t, description);
  organisatorius_termin_set_dauer(t, gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(dauer)));
  organisatorius_termin_set_mehrtaegig(t, gtk_check_button_get_active(GTK_CHECK_BUTTON(cb_mehrtaegig)));
  organisatorius_termin_set_tage(t, gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(anzahl_tage)));

  return t;
}