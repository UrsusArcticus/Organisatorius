#include "project_view.h"
#include "project.h"
#include "project_creation.h"

struct _ProjectView {
	GtkBox parent_instance;

	GtkWidget *menu;
	GListStore *projects;
  gboolean modified;
  GtkWindow *window;
  int selected_index;
};

struct _ProjectViewClass
{
  	GtkBoxClass parent_class;
};

G_DEFINE_TYPE(ProjectView, project_view, GTK_TYPE_BOX)

static void project_view_dispose (GObject *object) {
	G_OBJECT_CLASS(project_view_parent_class)->dispose (object);
}

static void project_view_finalize(GObject *object) {
	G_OBJECT_CLASS(project_view_parent_class)->finalize(object);
}

static void cp_pressed(GtkGestureClick *gesture, int, double x, double y, gpointer* d) {
	ProjectView *self = PROJECT_VIEW(d);
  gtk_popover_set_pointing_to(GTK_POPOVER(self->menu), &(const GdkRectangle){x,y,1,1});
  gtk_popover_popup(GTK_POPOVER (self->menu));
  self->selected_index = (int)ceil((y - 65.0f) / 20 - 1);
}

static void new_project_clicked(GtkButton* button, gpointer* self) {
	show_new_project_window(PROJECT_VIEW(self));
}

static void project_open(GtkWidget* widget, const char* action_name, GVariant* parameter) {
	g_print("open project");
}

static void delete_dlg_finish(GObject* source_object, GAsyncResult* res, gpointer data) {
  int r = gtk_alert_dialog_choose_finish(GTK_ALERT_DIALOG(source_object), res, NULL); // 0 = Ja, 1 = Nein
  if ( r == 0 ) {
    ProjectView *self = PROJECT_VIEW(data);
    g_list_store_remove(self->projects, self->selected_index);
    self->modified = TRUE;
  }
}

static void delete_project(GtkWidget* widget, const char* action_name, GVariant* parameter) {
  ProjectView *self = PROJECT_VIEW(widget);
  OrganisatoriusProject *project = ORGANISATORIUS_PROJECT(g_list_model_get_object(G_LIST_MODEL(self->projects), self->selected_index));
  GString *s = g_string_append(g_string_new("Soll das Projekt '"), organisatorius_project_get_name(project));
  GtkAlertDialog *dlg = gtk_alert_dialog_new(g_string_append(s, "' wirklich gelöscht werden?")->str);
  const char *btns[] = {"Ja", "Nein", NULL};
  gtk_alert_dialog_set_buttons(dlg, btns);
  gtk_alert_dialog_choose(dlg, self->window, NULL, delete_dlg_finish, self);
}

static void project_view_map(GtkWidget *widget) {
	ProjectView *self = PROJECT_VIEW(widget);

	GMenu *menu = g_menu_new();
  GMenuItem *menu_item_item1 = g_menu_item_new("Projekt öffnen", "project.open");
  GMenuItem *menu_item_delete = g_menu_item_new("Projekt löschen", "project.delete");
  g_menu_append_item(menu, menu_item_item1);
  g_menu_append_item(menu, menu_item_delete);
  g_object_unref(menu_item_item1);
  g_object_unref(menu_item_delete);

  self->menu = gtk_popover_menu_new_from_model(G_MENU_MODEL(menu));
  gtk_widget_set_parent(self->menu, widget);

  GtkGesture *gesture = gtk_gesture_click_new();
  gtk_gesture_single_set_button (GTK_GESTURE_SINGLE(gesture), 3);
  gtk_widget_add_controller(widget, GTK_EVENT_CONTROLLER(gesture));

  g_signal_connect(gesture, "pressed", G_CALLBACK(cp_pressed), self);

	GTK_WIDGET_CLASS(project_view_parent_class)->map(widget);
}

static void project_view_size_allocate(GtkWidget *widget, int width, int height, int baseline) {
	ProjectView *self = PROJECT_VIEW(widget);
	gtk_popover_present(GTK_POPOVER(self->menu));
}

static void project_view_class_init(ProjectViewClass *klass) {
	GObjectClass *object_class = G_OBJECT_CLASS (klass);
  GtkWidgetClass *widget_class = GTK_WIDGET_CLASS (klass);

  object_class->dispose = project_view_dispose;
  object_class->finalize = project_view_finalize;
  widget_class->map = project_view_map;
  widget_class->size_allocate = project_view_size_allocate;

  gtk_widget_class_install_action(widget_class, "project.open", NULL, project_open);
  gtk_widget_class_install_action(widget_class, "project.delete", NULL, delete_project);
}

static void setup_listitem(GtkSignalListItemFactory* factory, GtkListItem *list_item) {
  GtkWidget *label = gtk_label_new( "" );
  gtk_list_item_set_child( list_item, label );
}

static void bind_projectname_listitem(GtkSignalListItemFactory* self, GtkListItem *list_item) {
  GtkWidget* label = gtk_list_item_get_child( list_item );
  OrganisatoriusProject* p = ORGANISATORIUS_PROJECT(gtk_list_item_get_item(list_item));
  gtk_label_set_label(GTK_LABEL(label), organisatorius_project_get_name(p));
}

static void bind_project_description_listitem(GtkSignalListItemFactory* self, GtkListItem *list_item) {
  GtkWidget* label = gtk_list_item_get_child( list_item );
  OrganisatoriusProject* p = ORGANISATORIUS_PROJECT(gtk_list_item_get_item(list_item));
  gtk_label_set_label(GTK_LABEL(label), organisatorius_project_get_description(p));
}

static void bind_project_priority_listitem(GtkSignalListItemFactory *self, GtkListItem *list_item) {
  GtkWidget* label = gtk_list_item_get_child( list_item );
  OrganisatoriusProject* p = ORGANISATORIUS_PROJECT(gtk_list_item_get_item(list_item));
  gtk_label_set_label(GTK_LABEL(label), organisatorius_project_get_priority_as_string(p));
}

static void bind_project_scale_listitem(GtkSignalListItemFactory *self, GtkListItem *list_item) {
  GtkWidget* label = gtk_list_item_get_child(list_item);
  OrganisatoriusProject *p = ORGANISATORIUS_PROJECT(gtk_list_item_get_item(list_item));
  gtk_label_set_label(GTK_LABEL(label), organisatorius_project_get_scale_as_string(p));
}

static void project_view_init(ProjectView *self) {
	GtkWidget* new_button = gtk_button_new_with_label("Neues Projekt");
	gtk_box_append(GTK_BOX(self), new_button);
	gtk_orientable_set_orientation(GTK_ORIENTABLE(self), GTK_ORIENTATION_VERTICAL);
	gtk_box_set_spacing(GTK_BOX(self), 5);
	g_signal_connect(new_button, "clicked", G_CALLBACK(new_project_clicked), self);

	self->projects = g_list_store_new(ORGANISATORIUS_TYPE_PROJECT);
  GtkMultiSelection* project_selection_model = gtk_multi_selection_new(G_LIST_MODEL(self->projects));

  GtkWidget* project_view = gtk_column_view_new(GTK_SELECTION_MODEL(project_selection_model));

  GtkListItemFactory* projectname_factory = gtk_signal_list_item_factory_new();
  g_signal_connect(projectname_factory, "setup", G_CALLBACK(setup_listitem), NULL);
  g_signal_connect(projectname_factory, "bind", G_CALLBACK(bind_projectname_listitem), NULL);

  GtkColumnViewColumn *name_column = gtk_column_view_column_new("Name", projectname_factory);
  gtk_column_view_append_column(GTK_COLUMN_VIEW (project_view), name_column);

  GtkListItemFactory* description_factory = gtk_signal_list_item_factory_new();
  g_signal_connect(description_factory, "setup", G_CALLBACK(setup_listitem), NULL);
  g_signal_connect(description_factory, "bind", G_CALLBACK(bind_project_description_listitem), NULL);

  GtkColumnViewColumn *description_column = gtk_column_view_column_new("Beschreibung", description_factory);
  gtk_column_view_append_column(GTK_COLUMN_VIEW (project_view), description_column);

  GtkListItemFactory* priority_factory = gtk_signal_list_item_factory_new();
  g_signal_connect(priority_factory, "setup", G_CALLBACK(setup_listitem), NULL);
  g_signal_connect(priority_factory, "bind", G_CALLBACK(bind_project_priority_listitem), NULL);
  
  GtkColumnViewColumn *priority_column = gtk_column_view_column_new("Priorität", priority_factory);
  gtk_column_view_append_column(GTK_COLUMN_VIEW(project_view), priority_column);

  GtkListItemFactory* scale_factory = gtk_signal_list_item_factory_new();
  g_signal_connect(scale_factory, "setup", G_CALLBACK(setup_listitem), NULL);
  g_signal_connect(scale_factory, "bind", G_CALLBACK(bind_project_scale_listitem), NULL);

  GtkColumnViewColumn *scale_column = gtk_column_view_column_new("Größe/Umfang", scale_factory);
  gtk_column_view_append_column(GTK_COLUMN_VIEW(project_view), scale_column);
  
  gtk_box_append(GTK_BOX(self), project_view);

  self->modified = FALSE;
}

GtkWidget* project_view_new(GtkWindow *window) {
	ProjectView *instance = g_object_new(PROJECT_TYPE_VIEW, NULL);
  instance->window = window;
  return GTK_WIDGET(instance);
}

GListStore* project_view_get_list_store(ProjectView *self) {
	return self->projects;
}

gboolean project_view_is_modified(ProjectView *self) {
  return self->modified;
}

void project_view_reset_modified(ProjectView *self) {
  self->modified = FALSE;
}

void project_view_projects_add(ProjectView *self, OrganisatoriusProject *project) {
  g_list_store_append(self->projects, project);
  self->modified = TRUE;
}

