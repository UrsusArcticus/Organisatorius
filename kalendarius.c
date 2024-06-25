#include "termin_window.h"
#include "task.h"
#include "project.h"
#include "tools.h"
#include "cJSON/cJSON.h"

GListStore *kalender_store;
GListStore *tasks_store;


GtkWidget *task_window;
GtkWidget *task_title_widget;
GtkWidget *task_description_view;



void new_termin_callback(GtkButton* button, gpointer d) {
  g_list_store_append(kalender_store, get_termin());
}

void new_termin_clicked(GtkButton* button, gpointer d) {
  show_new_termin_window(new_termin_callback);
}

void new_task(GtkButton* button, gpointer d) {
  GtkEntryBuffer* title_buffer = gtk_text_get_buffer(GTK_TEXT (task_title_widget));
  const char* title_buffer_text = gtk_entry_buffer_get_text(title_buffer);
  char* title = copy_string ((char*)title_buffer_text);

  GtkTextBuffer *desc_buffer = gtk_text_view_get_buffer (GTK_TEXT_VIEW (task_description_view));
  GtkTextIter start, end;
  gtk_text_buffer_get_bounds (desc_buffer, &start, &end);
  char* description = gtk_text_buffer_get_text (desc_buffer, &start, &end, TRUE);

  KalendariusTask* t = kalendarius_task_new();
  kalendarius_task_set_name(t, title);
  kalendarius_task_set_description(t, description);
  g_list_store_append (tasks_store, t);
  gtk_window_close (GTK_WINDOW (task_window));
  gtk_window_destroy (GTK_WINDOW (task_window));
}

void show_new_task_window(GtkButton* button, gpointer d) {
  GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
  task_window = gtk_window_new();
  task_title_widget = gtk_text_new();
  task_description_view = gtk_text_view_new();
  gtk_window_set_default_size (GTK_WINDOW (task_window), 300, 400);
  gtk_box_append(GTK_BOX(box), task_title_widget);
  gtk_box_append(GTK_BOX(box), task_description_view);
  GtkWidget *button_ok = gtk_button_new();
  gtk_box_append(GTK_BOX(box), button_ok);
  gtk_button_set_label(GTK_BUTTON (button_ok), "OK");
  g_signal_connect(button_ok, "clicked", G_CALLBACK(new_task), NULL);
  gtk_window_set_child(GTK_WINDOW(task_window), box);
  gtk_window_present(GTK_WINDOW (task_window));
}

void setup_listitem(GtkSignalListItemFactory* factory, GtkListItem *list_item) {
  GtkWidget *label = gtk_label_new( "" );
  gtk_list_item_set_child( list_item, label );
}

void bind_betreff_listitem (GtkSignalListItemFactory* self, GtkListItem *list_item) {
  GtkWidget* label = gtk_list_item_get_child( list_item );
  KalendariusTermin* t = KALENDARIUS_TERMIN (gtk_list_item_get_item(list_item));
  gtk_label_set_label( GTK_LABEL( label ), kalendarius_termin_get_betreff(t));
}

void bind_datum_listitem (GtkSignalListItemFactory* self, GtkListItem *list_item) {
  GtkWidget* label = gtk_list_item_get_child( list_item );
  KalendariusTermin* t = KALENDARIUS_TERMIN (gtk_list_item_get_item(list_item));
  gtk_label_set_label( GTK_LABEL( label ), g_date_time_format (kalendarius_termin_get_time(t), "%e.%B %Y"));
}

void bind_info_listitem (GtkSignalListItemFactory* self, GtkListItem *list_item) {
  GtkWidget* label = gtk_list_item_get_child( list_item );
  KalendariusTermin* t = KALENDARIUS_TERMIN (gtk_list_item_get_item(list_item));
  gtk_label_set_label( GTK_LABEL( label ),  kalendarius_termin_get_info(t));
}

void bind_taskname_listitem (GtkSignalListItemFactory* self, GtkListItem *list_item) {
  GtkWidget* label = gtk_list_item_get_child( list_item );
  KalendariusTask* t = KALENDARIUS_TASK (gtk_list_item_get_item(list_item));
  gtk_label_set_label( GTK_LABEL( label ), kalendarius_task_get_name(t));
}

void bind_taskdescription_listitem (GtkSignalListItemFactory* self, GtkListItem *list_item) {
  GtkWidget* label = gtk_list_item_get_child( list_item );
  KalendariusTask* t = KALENDARIUS_TASK (gtk_list_item_get_item(list_item));
  gtk_label_set_label( GTK_LABEL( label ), kalendarius_task_get_description(t));
}

void bind_taskstatus_listitem (GtkSignalListItemFactory* self, GtkListItem *list_item) {
  GtkWidget* label = gtk_list_item_get_child( list_item );
  KalendariusTask* t = KALENDARIUS_TASK (gtk_list_item_get_item(list_item));
  int status = kalendarius_task_get_status(t);
  gtk_label_set_label( GTK_LABEL( label ), ( status == 0 ) ? "Offen" : "in Bearbeitung");
}

void setup_kalendar_page(GtkBox* kalender_panel) {
  GtkWidget *button_new_termin;
  button_new_termin = gtk_button_new();
  gtk_button_set_label(GTK_BUTTON (button_new_termin), "Neuer Termin");
  g_signal_connect(button_new_termin, "clicked", G_CALLBACK(new_termin_clicked), NULL);
  gtk_box_append(kalender_panel, button_new_termin);

  kalender_store = g_list_store_new(KALENDARIUS_TYPE_TERMIN);

  GtkMultiSelection* kalender_selection_model = gtk_multi_selection_new(G_LIST_MODEL(kalender_store));

  GtkWidget* kalender_view = gtk_column_view_new(GTK_SELECTION_MODEL (kalender_selection_model));

  GtkListItemFactory* betreff_factory = gtk_signal_list_item_factory_new();
  g_signal_connect(betreff_factory, "setup", G_CALLBACK(setup_listitem), NULL);
  g_signal_connect(betreff_factory, "bind", G_CALLBACK(bind_betreff_listitem), NULL);

  GtkColumnViewColumn *betreff_column = gtk_column_view_column_new("Betreff", betreff_factory);
  gtk_column_view_column_set_resizable(betreff_column, TRUE);
  gtk_column_view_append_column(GTK_COLUMN_VIEW (kalender_view), betreff_column);

  GtkListItemFactory* datum_factory = gtk_signal_list_item_factory_new();
  g_signal_connect(datum_factory, "setup", G_CALLBACK(setup_listitem), NULL);
  g_signal_connect(datum_factory, "bind", G_CALLBACK(bind_datum_listitem), NULL);
  
  GtkColumnViewColumn *datum_column = gtk_column_view_column_new("Datum", datum_factory);
  gtk_column_view_column_set_resizable(datum_column, TRUE);
  gtk_column_view_append_column(GTK_COLUMN_VIEW (kalender_view), datum_column);

  GtkListItemFactory* info_factory = gtk_signal_list_item_factory_new();
  g_signal_connect(info_factory, "setup", G_CALLBACK(setup_listitem), NULL);
  g_signal_connect(info_factory, "bind", G_CALLBACK(bind_info_listitem), NULL);
  
  GtkColumnViewColumn *info_column = gtk_column_view_column_new("Info", info_factory);
  gtk_column_view_column_set_expand(info_column, TRUE);
  gtk_column_view_append_column(GTK_COLUMN_VIEW (kalender_view), info_column);

  gtk_box_append(kalender_panel, kalender_view);
}

void setup_tasks_page(GtkBox* tasks_panel) {
  GtkWidget* new_button = gtk_button_new();
  gtk_button_set_label(GTK_BUTTON(new_button), "Neue Aufgabe");
  gtk_box_append(tasks_panel, new_button);
  g_signal_connect(new_button, "clicked", G_CALLBACK(show_new_task_window), NULL);

  tasks_store = g_list_store_new(KALENDARIUS_TYPE_TASK);
  GtkMultiSelection* task_selection_model = gtk_multi_selection_new(G_LIST_MODEL(tasks_store));

  GtkWidget* task_view = gtk_column_view_new(GTK_SELECTION_MODEL (task_selection_model));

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

  gtk_box_append(tasks_panel, task_view);
}

static void activate(GtkApplication *app, gpointer user_data) {
  GtkWidget *window;
  GtkWidget *pages;
  GtkWidget *kalender_panel;
  GtkWidget *kalender_label;
  GtkWidget *aufgaben_label;
  GtkWidget *aufgaben_panel;
  GtkWidget *project_label;
  GtkWidget *project_panel;
  
  window = gtk_application_window_new (app);
  gtk_window_set_title (GTK_WINDOW (window), "Kalendarius");
  gtk_window_set_default_size (GTK_WINDOW (window), 600, 400);

  kalender_label = gtk_label_new("Kalender");
  kalender_panel = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);

  aufgaben_label = gtk_label_new("Aufgaben");
  aufgaben_panel = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);

  project_label = gtk_label_new("Projects");
  project_panel = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);

  setup_kalendar_page(GTK_BOX(kalender_panel));
  setup_tasks_page(GTK_BOX (aufgaben_panel));
  
  pages = gtk_notebook_new();
  gtk_notebook_append_page(GTK_NOTEBOOK (pages), kalender_panel, kalender_label);
  gtk_notebook_append_page(GTK_NOTEBOOK (pages), aufgaben_panel, aufgaben_label);
  gtk_notebook_append_page(GTK_NOTEBOOK (pages), project_panel, project_label);
  gtk_window_set_child(GTK_WINDOW (window), pages);

  gtk_application_window_set_show_menubar(GTK_APPLICATION_WINDOW (window), TRUE);
  gtk_window_present (GTK_WINDOW (window));
}

void save_file () {
  g_print ( "Save the data to a file.\n");
  FILE * f = fopen ("/home/philipp/dev/kalendarius/kalendarius.json", "w");
  cJSON * kData = cJSON_CreateObject();
  cJSON * tasks = cJSON_CreateArray();
  cJSON_AddItemToObject (kData, "tasks", tasks);
  int tasks_length = g_list_model_get_n_items ( G_LIST_MODEL (tasks_store));
  for ( int i = 0; i < tasks_length; i++ ) {
    cJSON * task = cJSON_CreateObject();
    KalendariusTask * t = KALENDARIUS_TASK (g_list_model_get_item ( G_LIST_MODEL (tasks_store), i));
    cJSON_AddItemToObject(task, "name", cJSON_CreateString (kalendarius_task_get_name (t)));
    cJSON_AddItemToObject(task, "description", cJSON_CreateString (kalendarius_task_get_description (t)));
    cJSON_AddItemToObject(task, "status", cJSON_CreateNumber(kalendarius_task_get_status(t)));
    cJSON_AddItemToObject (tasks, "task", task);
  }
  fputs ( cJSON_Print(kData), f );
  fclose ( f );
  cJSON_Delete(kData);
}

void load_file () {
  g_print ( "Load Data from file.\n" );
  FILE * f = fopen ("/home/philipp/dev/kalendarius/kalendarius.json", "r");
  fseek (f, 0, SEEK_END);
  long size = ftell (f);
  fseek (f, 0, SEEK_SET);
  char file_content [size];
  fread (file_content, 1, size, f);
  fclose (f);
  //g_print (file_content);
  cJSON *kData = cJSON_Parse (file_content);
  cJSON *tasks = cJSON_GetObjectItemCaseSensitive (kData, "tasks");
  cJSON *task = NULL;
  cJSON_ArrayForEach(task, tasks) {
    KalendariusTask* t = kalendarius_task_new();
    cJSON* task_name = cJSON_GetObjectItemCaseSensitive (task, "name");
    kalendarius_task_set_name(t, copy_string(task_name->valuestring));
    cJSON* task_description = cJSON_GetObjectItemCaseSensitive (task, "description");
    kalendarius_task_set_description(t, copy_string(task_description->valuestring));
    cJSON* task_status = cJSON_GetObjectItemCaseSensitive (task, "status");
    kalendarius_task_set_status (t, task_status->valueint);
    g_list_store_append (tasks_store, t);
  }
  cJSON_Delete (kData);
}

void menu_action_callback (GSimpleAction *action,
                            G_GNUC_UNUSED GVariant *parameter,
                            G_GNUC_UNUSED gpointer data) {

  const gchar * action_name = g_action_get_name ( G_ACTION (action) );

  if ( g_ascii_strcasecmp( action_name, "save" ) == 0 ) {
    save_file ();
  }
  if ( g_ascii_strcasecmp( action_name, "load" ) == 0 ) {
    load_file ();
  }
}

void startup (GtkApplication *app) {

  const GActionEntry menu_actions[] = {
    { "save", menu_action_callback, NULL, NULL, NULL, { 0, 0, 0 } },
    { "load", menu_action_callback, NULL, NULL, NULL, { 0, 0, 0 } },
  };

  g_action_map_add_action_entries ( G_ACTION_MAP (app), menu_actions, G_N_ELEMENTS (menu_actions), app);

  GMenu * app_menu, * file_menu;
  GMenuItem *menu_item;

  file_menu = g_menu_new();
  g_menu_append ( file_menu, "Speichern", "app.save" );
  g_menu_append ( file_menu, "Laden", "app.load" );
  app_menu = g_menu_new();
  g_menu_append_submenu(app_menu, "Datei", G_MENU_MODEL(file_menu));
  gtk_application_set_menubar(app, G_MENU_MODEL(app_menu));
  g_object_unref(file_menu);
  g_object_unref(app_menu);
}

int main (int argc, char **argv) {
  GtkApplication *app;
  int status;

  app = gtk_application_new ("org.gtk.example", G_APPLICATION_DEFAULT_FLAGS);
  g_signal_connect (app, "startup", G_CALLBACK (startup), NULL);
  g_signal_connect (app, "activate", G_CALLBACK (activate), NULL);
  status = g_application_run (G_APPLICATION (app), argc, argv);
  g_object_unref (app);

  return status;
}

