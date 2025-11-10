#include "backup.h"
#include "backup_view.h"
#include "backup_window.h"

struct _BackupView {
	GtkBox parent_instance;
	GtkWindow *wnd;
	gboolean modified;
	GListStore *backups;
	GtkSingleSelection *selection_model;
};

G_DEFINE_TYPE (BackupView, backup_view, GTK_TYPE_BOX)

static void backup_view_dispose (GObject *object) {
	G_OBJECT_CLASS(backup_view_parent_class)->dispose (object);
}

static void backup_view_finalize(GObject *object) {
	G_OBJECT_CLASS(backup_view_parent_class)->finalize(object);
}

static void backup_view_size_allocate(GtkWidget *widget, int width, int height, int baseline) {}

static void backup_view_map(GtkWidget *widget) {}

static void backup_view_class_init(BackupViewClass *klass) {
	GObjectClass *object_class = G_OBJECT_CLASS (klass);
  GtkWidgetClass *widget_class = GTK_WIDGET_CLASS (klass);

  object_class->dispose = backup_view_dispose;
  object_class->finalize = backup_view_finalize;
  //widget_class->map = backup_view_map;
  //widget_class->size_allocate = backup_view_size_allocate;
}

static void new_backup_clicked(GtkButton* button, gpointer d) {
	show_new_backup_window(BACKUP_VIEW(d));
}

static void setup_listitem(GtkSignalListItemFactory* factory, GtkListItem *list_item) {
  GtkWidget *label = gtk_label_new("");
  gtk_list_item_set_child(list_item, label);
}

static void bind_name_listitem (GtkSignalListItemFactory* self, GtkListItem *list_item) {
  GtkWidget* label = gtk_list_item_get_child( list_item );
  OrganisatoriusBackup* bu = ORGANISATORIUS_BACKUP (gtk_list_item_get_item(list_item));
  gtk_label_set_label( GTK_LABEL( label ),  organisatorius_backup_get_title(bu));
}

static void bind_path_item(GtkSignalListItemFactory* self, GtkListItem *list_item) {
	GtkWidget* label = gtk_list_item_get_child( list_item );
  OrganisatoriusBackup* bu = ORGANISATORIUS_BACKUP (gtk_list_item_get_item(list_item));
  gtk_label_set_label( GTK_LABEL( label ),  organisatorius_backup_get_source(bu));
}

static void bind_lastdone_item(GtkSignalListItemFactory* self, GtkListItem *list_item) {
	GtkWidget* label = gtk_list_item_get_child( list_item );
  OrganisatoriusBackup* bu = ORGANISATORIUS_BACKUP (gtk_list_item_get_item(list_item));
  GDateTime *ld = organisatorius_backup_get_last_done(bu);
  gtk_label_set_label( GTK_LABEL( label ), ld == NULL ? "Nie" : g_date_time_format(ld, "%e.%B %Y %H:%M"));
}

static void backup_view_init(BackupView *instance) {
	GtkWidget* new_button = gtk_button_new_with_label("Neues Backup");
	gtk_orientable_set_orientation(GTK_ORIENTABLE(instance), GTK_ORIENTATION_VERTICAL);
	gtk_box_set_spacing(GTK_BOX(instance), 5);
	g_signal_connect(new_button, "clicked", G_CALLBACK(new_backup_clicked), instance);
	gtk_box_append(GTK_BOX(instance), new_button);

	instance->backups = g_list_store_new(BACKUP_TYPE_VIEW);

	GtkMultiSelection* backup_selection_model = gtk_multi_selection_new(G_LIST_MODEL(instance->backups));
	GtkWidget* backup_view = gtk_column_view_new(GTK_SELECTION_MODEL(backup_selection_model));

	GtkListItemFactory *name_factory = gtk_signal_list_item_factory_new();
  g_signal_connect(name_factory, "setup", G_CALLBACK(setup_listitem), NULL);
  g_signal_connect(name_factory, "bind", G_CALLBACK(bind_name_listitem), NULL);

	GtkColumnViewColumn *col_name = gtk_column_view_column_new("Name", name_factory);
	gtk_column_view_append_column(GTK_COLUMN_VIEW (backup_view), col_name);

	GtkListItemFactory *path_factory = gtk_signal_list_item_factory_new();
	g_signal_connect(path_factory, "setup", G_CALLBACK(setup_listitem), NULL);
	g_signal_connect(path_factory, "bind", G_CALLBACK(bind_path_item), NULL);

	GtkColumnViewColumn *col_path = gtk_column_view_column_new("Pfad", path_factory);
	gtk_column_view_column_set_resizable(col_path, TRUE);
	gtk_column_view_append_column(GTK_COLUMN_VIEW(backup_view), col_path);

	GtkListItemFactory *lastdone_factory = gtk_signal_list_item_factory_new();
	g_signal_connect(lastdone_factory, "setup", G_CALLBACK(setup_listitem), NULL);
	g_signal_connect(lastdone_factory, "bind", G_CALLBACK(bind_lastdone_item), NULL);

	GtkColumnViewColumn *col_last_done = gtk_column_view_column_new("Zuletzt ausgeführt", lastdone_factory);
	gtk_column_view_append_column(GTK_COLUMN_VIEW(backup_view), col_last_done);

	gtk_box_append(GTK_BOX(instance), backup_view);
	instance->modified = FALSE;
}

GtkWidget* backup_view_new(GtkWindow *wnd) {
	BackupView *instance = g_object_new(BACKUP_TYPE_VIEW, NULL);
	instance->wnd = wnd;
	return GTK_WIDGET(instance);
}

GListStore* backup_view_get_list_store(BackupView *self) {
	return self->backups;
}