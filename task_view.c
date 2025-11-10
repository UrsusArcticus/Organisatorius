#include "task_creation.h"

#include <math.h>

struct _TaskView {
	GtkBox parent_instance;

	GtkWidget *menu;
	GListStore *tasks;
  gboolean modified;
  int selected_index;
  GtkWindow *window;
  GtkSingleSelection* task_selection_model;
};

G_DEFINE_TYPE(TaskView, task_view, GTK_TYPE_BOX)

static void task_view_dispose (GObject *object) {
	G_OBJECT_CLASS(task_view_parent_class)->dispose (object);
}

static void task_view_finalize(GObject *object) {
	G_OBJECT_CLASS(task_view_parent_class)->finalize(object);
}

static void cp_pressed(GtkGestureClick *gesture, int, double x, double y, gpointer* d) {
  TaskView *self = TASK_VIEW(d);
  self->selected_index = gtk_single_selection_get_selected(self->task_selection_model); //(int)ceil((y - 65.0f) / 20 - 1);
  OrganisatoriusTask *t = ORGANISATORIUS_TASK(g_list_model_get_object(G_LIST_MODEL(self->tasks), self->selected_index));
  int status = organisatorius_task_get_status(t);
  GMenu *menu = g_menu_new();
  GMenuItem *menu_item_open = g_menu_item_new("Aufgabe oeffnen", "task.open");
  GMenuItem *menu_item_delete = g_menu_item_new("Aufgabe löschen", "task.delete");
  g_menu_append_item(menu, menu_item_open);
  g_menu_append_item(menu, menu_item_delete);
  g_object_unref(menu_item_open);
  g_object_unref(menu_item_delete);
  if (status == 0) {
    GMenuItem *menu_item_begin = g_menu_item_new("Aufgabe starten", "task.start");
    g_menu_append_item(menu, menu_item_begin);
    g_object_unref(menu_item_begin);
    GMenuItem *menu_item_discard = g_menu_item_new("Aufgabe verwerfen", "task.discard");
    g_menu_append_item(menu, menu_item_discard);
    g_object_unref(menu_item_discard);
  }
  if (status == 1) {
    GMenuItem *menu_item_done = g_menu_item_new("Aufgabe erledigt", "task.done");
    g_menu_append_item(menu, menu_item_done);
    g_object_unref(menu_item_done);
    GMenuItem *menu_item_cancel = g_menu_item_new("Aufgabe abbrechen", "task.cancel");
    g_menu_append_item(menu, menu_item_cancel);
    g_object_unref(menu_item_cancel);
  }
  self->menu = gtk_popover_menu_new_from_model(G_MENU_MODEL(menu));
  gtk_widget_set_parent(self->menu, GTK_WIDGET(self));
  gtk_popover_set_pointing_to(GTK_POPOVER(self->menu), &(const GdkRectangle){x,y,1,1});
  gtk_popover_popup(GTK_POPOVER(self->menu));
  
}

static void new_task_click(GtkButton *button, gpointer* self) {
  show_new_task_window(TASK_VIEW(self));
}

static void task_open(GtkWidget* widget, const char* action_name, GVariant* parameter) {
  g_print("Aufgabe oeffnen");
}

static void delete_dlg_finish(GObject* source_object, GAsyncResult* res, gpointer data) {
  int r = gtk_alert_dialog_choose_finish(GTK_ALERT_DIALOG(source_object), res, NULL); // 0 = Ja, 1 = Nein
  if ( r == 0 ) {
    TaskView *self = TASK_VIEW(data);
    g_list_store_remove(self->tasks, self->selected_index);
    self->modified = TRUE;
  }
}

static void task_delete(GtkWidget* widget, const char* action_name, GVariant* parameter) {
  TaskView *self = TASK_VIEW(widget);
  OrganisatoriusTask *t = ORGANISATORIUS_TASK(g_list_model_get_object(G_LIST_MODEL(self->tasks), self->selected_index));
  GString *s = g_string_append(g_string_new("Soll die Aufgabe '"), organisatorius_task_get_name(t));
  GtkAlertDialog *dlg = gtk_alert_dialog_new(g_string_append(s, "' gelöscht werden werden?")->str);
  const char* btns[] = {"Ja", "Nein", NULL};
  gtk_alert_dialog_set_buttons(dlg, btns);
  gtk_alert_dialog_choose(dlg, self->window, NULL, delete_dlg_finish, self);
}

static void task_status(GtkWidget* widget, const char* action_name, GVariant* parameter) {
  int status = 0;
  if (strcmp(action_name, "task.start") == 0) {
    status = 1;
  }
  if (strcmp(action_name, "task.done") == 0) {
    status = 2;
  }
  if (strcmp(action_name, "task.cancel") == 0) {
    status = 3;
  }
  if (strcmp(action_name, "task.discard") == 0) {
    status = 4;
  }
  TaskView *self = TASK_VIEW(widget);
  organisatorius_task_set_status(ORGANISATORIUS_TASK(g_list_model_get_object(G_LIST_MODEL(self->tasks), self->selected_index)), status);
  self->modified = TRUE;
}

static void task_view_map(GtkWidget *widget) {
  TaskView *self = TASK_VIEW(widget);

  GtkGesture *gesture = gtk_gesture_click_new();
  gtk_gesture_single_set_button (GTK_GESTURE_SINGLE(gesture), 3);
  gtk_widget_add_controller(widget, GTK_EVENT_CONTROLLER(gesture));

  g_signal_connect(gesture, "pressed", G_CALLBACK(cp_pressed), self);

  GTK_WIDGET_CLASS(task_view_parent_class)->map(widget);
}

static void task_view_size_allocate(GtkWidget *widget, int width, int height, int baseline) {
  TaskView* self = TASK_VIEW(widget);
  gtk_popover_present(GTK_POPOVER(self->menu));
}

static void task_view_class_init(TaskViewClass *klass) {
  GObjectClass *object_class = G_OBJECT_CLASS(klass);
  GtkWidgetClass *widget_class = GTK_WIDGET_CLASS(klass);

  object_class->dispose = task_view_dispose;
  object_class->finalize = task_view_finalize;
  widget_class->map = task_view_map;
  widget_class->size_allocate = task_view_size_allocate;

  gtk_widget_class_install_action(widget_class, "task.open", NULL, task_open);
  gtk_widget_class_install_action(widget_class, "task.delete", NULL, task_delete);
  gtk_widget_class_install_action(widget_class, "task.start", NULL, task_status);
  gtk_widget_class_install_action(widget_class, "task.done", NULL, task_status);
  gtk_widget_class_install_action(widget_class, "task.cancel", NULL, task_status);
  gtk_widget_class_install_action(widget_class, "task.discard", NULL, task_status);
}

static void setup_listitem(GtkSignalListItemFactory* factory, GtkListItem *list_item) {
  GtkWidget *label = gtk_label_new("");
  gtk_list_item_set_child(list_item, label);
}

static void bind_taskname_listitem (GtkSignalListItemFactory* self, GtkListItem *list_item) {
  GtkWidget* label = gtk_list_item_get_child( list_item );
  OrganisatoriusTask* t = ORGANISATORIUS_TASK (gtk_list_item_get_item(list_item));
  gtk_label_set_label( GTK_LABEL( label ), organisatorius_task_get_name(t));
}

static void bind_taskdescription_listitem (GtkSignalListItemFactory* self, GtkListItem *list_item) {
  GtkWidget* label = gtk_list_item_get_child( list_item );
  OrganisatoriusTask* t = ORGANISATORIUS_TASK (gtk_list_item_get_item(list_item));
  gtk_label_set_label( GTK_LABEL( label ), organisatorius_task_get_description_fl(t));
  g_object_bind_property(t, "description-fl", label, "label", 0);
}

static void bind_taskstatus_listitem (GtkSignalListItemFactory* self, GtkListItem *list_item) {
  GtkWidget* label = gtk_list_item_get_child( list_item );
  OrganisatoriusTask* t = ORGANISATORIUS_TASK (gtk_list_item_get_item(list_item));
  gtk_label_set_label( GTK_LABEL( label ), organisatorius_task_get_status_as_string(t));
  g_object_bind_property(t, "status-as-string", label, "label", 0);
}

static void task_view_init(TaskView *instance) {

  gtk_orientable_set_orientation(GTK_ORIENTABLE(instance), GTK_ORIENTATION_VERTICAL);
  
  GtkWidget* new_button = gtk_button_new_with_label("Neue Aufgabe");
  gtk_box_append(GTK_BOX(instance), new_button);
  g_signal_connect(new_button, "clicked", G_CALLBACK(new_task_click), instance);

  instance->tasks = g_list_store_new(ORGANISATORIUS_TYPE_TASK);

  instance->task_selection_model = gtk_single_selection_new(G_LIST_MODEL(instance->tasks));

  GtkWidget* task_view = gtk_column_view_new(GTK_SELECTION_MODEL (instance->task_selection_model));
  gtk_column_view_set_single_click_activate(GTK_COLUMN_VIEW(task_view), TRUE);

  GtkListItemFactory* taskname_factory = gtk_signal_list_item_factory_new();
  g_signal_connect(taskname_factory, "setup", G_CALLBACK(setup_listitem), NULL);
  g_signal_connect(taskname_factory, "bind", G_CALLBACK(bind_taskname_listitem), NULL);

  GtkColumnViewColumn *name_column = gtk_column_view_column_new("Name", taskname_factory);
  gtk_column_view_append_column(GTK_COLUMN_VIEW (task_view), name_column);

  GtkListItemFactory* taskdesc_factory = gtk_signal_list_item_factory_new();
  g_signal_connect(taskdesc_factory, "setup", G_CALLBACK(setup_listitem), NULL);
  g_signal_connect(taskdesc_factory, "bind", G_CALLBACK(bind_taskdescription_listitem), NULL);
  
  GtkColumnViewColumn *description_column = gtk_column_view_column_new("Beschreibung", taskdesc_factory);
  gtk_column_view_append_column(GTK_COLUMN_VIEW (task_view), description_column);

  GtkListItemFactory* taskstatus_factory = gtk_signal_list_item_factory_new();
  g_signal_connect(taskstatus_factory, "setup", G_CALLBACK(setup_listitem), NULL);
  g_signal_connect(taskstatus_factory, "bind", G_CALLBACK(bind_taskstatus_listitem), NULL);
  
  GtkColumnViewColumn *status_column = gtk_column_view_column_new("Status", taskstatus_factory);
  gtk_column_view_append_column(GTK_COLUMN_VIEW (task_view), status_column);

  gtk_box_append(GTK_BOX(instance), task_view);

  instance->modified = FALSE;
}

GtkWidget* task_view_new(GtkWindow *window) {
  TaskView *instance = g_object_new(TASK_TYPE_VIEW, NULL);
  instance->window = window;
  return GTK_WIDGET(instance);
}

GListStore* task_view_get_list_store(TaskView *self) {
  return self->tasks;
}

gboolean task_view_is_modified(TaskView *self) {
  return self->modified;
}

void task_view_reset_modified(TaskView *self) {
  self->modified = FALSE;
}

void task_view_set_modified_true(TaskView *self) {
  self->modified = TRUE;
}

void task_view_tasks_add(TaskView *self, OrganisatoriusTask *task) {
  g_list_store_append(self->tasks, task);
  self->modified = TRUE;
}
