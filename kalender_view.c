#include "kalender_view.h"
#include "termin_window.h"


struct _KalenderView {
	GtkBox parent_instance;

	GtkWidget *menu;
	GListStore *termine;
  gboolean modified;
};

G_DEFINE_TYPE(KalenderView, kalender_view, GTK_TYPE_BOX)

static void kalender_view_dispose (GObject *object) {
	G_OBJECT_CLASS(kalender_view_parent_class)->dispose (object);
}

static void kalender_view_finalize(GObject *object) {
	G_OBJECT_CLASS(kalender_view_parent_class)->finalize(object);
}

static void cp_pressed(GtkGestureClick *click, int, double x, double y, gpointer* d) {
  KalenderView *self = KALENDER_VIEW(d);
  gtk_popover_set_pointing_to(GTK_POPOVER(self->menu), &(const GdkRectangle){x,y,1,1});
  gtk_popover_popup(GTK_POPOVER(self->menu));
}

static void new_termin_clicked(GtkButton* button, gpointer d) {
  KalenderView *self = KALENDER_VIEW(d);
  show_new_termin_window(self);
}

static void kalender_view_map(GtkWidget *widget) {
  KalenderView *self = KALENDER_VIEW(widget);

  GMenu *menu = g_menu_new();
  GMenuItem *menu_item_open = g_menu_item_new("Termin oeffnen", "kalender.open");
  GMenuItem *menu_item_delete = g_menu_item_new("Termin löschen", "kalender.delete");
  g_menu_append_item(menu, menu_item_open);
  g_menu_append_item(menu, menu_item_delete);
  g_object_unref(menu_item_open);
  g_object_unref(menu_item_delete);

  self->menu = gtk_popover_menu_new_from_model(G_MENU_MODEL(menu));
  gtk_widget_set_parent(self->menu, widget);

  GtkGesture *gesture = gtk_gesture_click_new();
  gtk_gesture_single_set_button (GTK_GESTURE_SINGLE(gesture), 3);
  gtk_widget_add_controller(widget, GTK_EVENT_CONTROLLER(gesture));

  g_signal_connect(gesture, "pressed", G_CALLBACK(cp_pressed), self);

  GTK_WIDGET_CLASS(kalender_view_parent_class)->map(widget);
}

static void kalender_view_size_allocate(GtkWidget *widget, int width, int height, int baseline) {
  KalenderView *self = KALENDER_VIEW(widget);
  gtk_popover_present(GTK_POPOVER(self->menu));
}

static void kalender_view_class_init(KalenderViewClass *klass) {
  GObjectClass *object_class = G_OBJECT_CLASS(klass);
  GtkWidgetClass *widget_class = GTK_WIDGET_CLASS(klass);

  object_class->dispose = kalender_view_dispose;
  object_class->finalize = kalender_view_finalize;
  widget_class->map = kalender_view_map;
  widget_class->size_allocate = kalender_view_size_allocate;
}

void setup_listitem(GtkSignalListItemFactory* factory, GtkListItem *list_item) {
  GtkWidget *label = gtk_label_new("");
  gtk_list_item_set_child(list_item, label);
}

void bind_betreff_termin_listitem (GtkSignalListItemFactory* self, GtkListItem *list_item) {
  GtkWidget* label = gtk_list_item_get_child( list_item );
  KalendariusTermin* t = KALENDARIUS_TERMIN (gtk_list_item_get_item(list_item));
  gtk_label_set_label( GTK_LABEL( label ), kalendarius_termin_get_betreff(t));
}

void bind_datum_termin_listitem (GtkSignalListItemFactory* self, GtkListItem *list_item) {
  GtkWidget* label = gtk_list_item_get_child( list_item );
  KalendariusTermin* t = KALENDARIUS_TERMIN (gtk_list_item_get_item(list_item));
  gtk_label_set_label( GTK_LABEL( label ), g_date_time_format (kalendarius_termin_get_time(t), "%e.%B %Y"));
}

void bind_zeit_termin_listitem(GtkSignalListItemFactory* self, GtkListItem *list_item) {
  GtkWidget* label = gtk_list_item_get_child( list_item );
  KalendariusTermin* t = KALENDARIUS_TERMIN (gtk_list_item_get_item(list_item));
  gtk_label_set_label( GTK_LABEL( label ), g_date_time_format(kalendarius_termin_get_time(t), "%H:%M"));
}

void bind_dauer_termin_listitem(GtkSignalListItemFactory* self, GtkListItem *list_item) {
  GtkWidget* label = gtk_list_item_get_child( list_item );
  KalendariusTermin* t = KALENDARIUS_TERMIN (gtk_list_item_get_item(list_item));
  gtk_label_set_label( GTK_LABEL( label ), kalendarius_termin_get_dauer_as_string(t));
}

void bind_info_termin_listitem (GtkSignalListItemFactory* self, GtkListItem *list_item) {
  GtkWidget* label = gtk_list_item_get_child( list_item );
  KalendariusTermin* t = KALENDARIUS_TERMIN (gtk_list_item_get_item(list_item));
  gtk_label_set_label( GTK_LABEL( label ),  kalendarius_termin_get_info(t));
}

static void kalender_view_init(KalenderView *instance) {
  instance->termine = g_list_store_new(KALENDARIUS_TYPE_TERMIN);
  gtk_orientable_set_orientation(GTK_ORIENTABLE(instance), GTK_ORIENTATION_VERTICAL);

  GtkWidget *button_new_termin;
  button_new_termin = gtk_button_new();
  gtk_button_set_label(GTK_BUTTON (button_new_termin), "Neuer Termin");
  g_signal_connect(button_new_termin, "clicked", G_CALLBACK(new_termin_clicked), instance);
  gtk_box_append(GTK_BOX(instance), button_new_termin);

  GtkMultiSelection* kalender_selection_model = gtk_multi_selection_new(G_LIST_MODEL(instance->termine));

  GtkWidget* kalender_view = gtk_column_view_new(GTK_SELECTION_MODEL (kalender_selection_model));

  GtkListItemFactory* betreff_factory = gtk_signal_list_item_factory_new();
  g_signal_connect(betreff_factory, "setup", G_CALLBACK(setup_listitem), NULL);
  g_signal_connect(betreff_factory, "bind", G_CALLBACK(bind_betreff_termin_listitem), NULL);

  GtkColumnViewColumn *betreff_column = gtk_column_view_column_new("Betreff", betreff_factory);
  gtk_column_view_column_set_resizable(betreff_column, TRUE);
  gtk_column_view_append_column(GTK_COLUMN_VIEW (kalender_view), betreff_column);

  GtkListItemFactory* datum_factory = gtk_signal_list_item_factory_new();
  g_signal_connect(datum_factory, "setup", G_CALLBACK(setup_listitem), NULL);
  g_signal_connect(datum_factory, "bind", G_CALLBACK(bind_datum_termin_listitem), NULL);
  
  GtkColumnViewColumn *datum_column = gtk_column_view_column_new("Datum", datum_factory);
  gtk_column_view_column_set_resizable(datum_column, TRUE);
  gtk_column_view_append_column(GTK_COLUMN_VIEW (kalender_view), datum_column);

  GtkListItemFactory* zeit_factory = gtk_signal_list_item_factory_new();
  g_signal_connect(zeit_factory, "setup", G_CALLBACK(setup_listitem), NULL);
  g_signal_connect(zeit_factory, "bind", G_CALLBACK(bind_zeit_termin_listitem), NULL);
  
  GtkColumnViewColumn *zeit_column = gtk_column_view_column_new("Uhrzeit", zeit_factory);
  gtk_column_view_column_set_resizable(zeit_column, TRUE);
  gtk_column_view_append_column(GTK_COLUMN_VIEW (kalender_view), zeit_column);

  GtkListItemFactory* dauer_factory = gtk_signal_list_item_factory_new();
  g_signal_connect(dauer_factory, "setup", G_CALLBACK(setup_listitem), NULL);
  g_signal_connect(dauer_factory, "bind", G_CALLBACK(bind_dauer_termin_listitem), NULL);
  
  GtkColumnViewColumn *dauer_column = gtk_column_view_column_new("Dauer", dauer_factory);
  gtk_column_view_column_set_resizable(dauer_column, TRUE);
  gtk_column_view_append_column(GTK_COLUMN_VIEW (kalender_view), dauer_column);

  GtkListItemFactory* info_factory = gtk_signal_list_item_factory_new();
  g_signal_connect(info_factory, "setup", G_CALLBACK(setup_listitem), NULL);
  g_signal_connect(info_factory, "bind", G_CALLBACK(bind_info_termin_listitem), NULL);

  GtkColumnViewColumn *info_column = gtk_column_view_column_new("Info", info_factory);
  gtk_column_view_column_set_expand(info_column, TRUE);
  gtk_column_view_append_column(GTK_COLUMN_VIEW (kalender_view), info_column);

  gtk_box_append(GTK_BOX(instance), kalender_view);

  instance->modified = FALSE;
}

GtkWidget* kalender_view_new() {
  return g_object_new(KALENDER_TYPE_VIEW, NULL);
}

GListStore* kalender_view_get_list_store(KalenderView *self) {
  return self->termine;
}

gboolean kalender_view_is_modified(KalenderView *self) {
  return self->modified;
}

void kalender_view_reset_modified(KalenderView *self) {
  self->modified = FALSE;
}

void kalender_view_termin_add(KalenderView *self, KalendariusTermin *t) {
  g_list_store_append(self->termine, t);
  self->modified = TRUE;
}