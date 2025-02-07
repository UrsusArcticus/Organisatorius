#include "task.h"
#include "file.h"
#include "tools.h"
#include "config.h"
#include "kalender_view.h"
#include "task_view.h"
#include "project_view.h"

Config *config = NULL;
GtkWidget *window;

GtkWidget *kalender_view;
GtkWidget *project_view;
GtkWidget *aufgaben_view;

void init_config() {
  config = load_config();
  if (config == NULL) {
    config = create_empty_config();
    return;
  }
  load_file(config->data_file, kalender_view_get_list_store(KALENDER_VIEW(kalender_view)), task_view_get_list_store(TASK_VIEW(aufgaben_view)),
    project_view_get_list_store(PROJECT_VIEW(project_view)));
}

gboolean close_request(GtkWindow* self, gpointer user_data) {
  save_config(config);
  return FALSE;
}

static void activate(GtkApplication *app, gpointer user_data) {
  GtkWidget *pages;
  GtkWidget *kalender_label;
  GtkWidget *aufgaben_label;
  GtkWidget *project_label;
  
  window = gtk_application_window_new (app);
  gtk_window_set_title (GTK_WINDOW (window), "Kalendarius");
  gtk_window_set_default_size (GTK_WINDOW (window), 600, 400);

  kalender_label = gtk_label_new("Kalender");
  kalender_view = kalender_view_new();

  aufgaben_label = gtk_label_new("Aufgaben");
  aufgaben_view = task_view_new();

  project_label = gtk_label_new("Projekte");
  project_view = project_view_new();
  
  pages = gtk_notebook_new();
  gtk_notebook_append_page(GTK_NOTEBOOK (pages), kalender_view, kalender_label);
  gtk_notebook_append_page(GTK_NOTEBOOK (pages), aufgaben_view, aufgaben_label);
  gtk_notebook_append_page(GTK_NOTEBOOK (pages), project_view, project_label);
  gtk_window_set_child(GTK_WINDOW (window), pages);

  gtk_application_window_set_show_menubar(GTK_APPLICATION_WINDOW (window), TRUE);
  g_signal_connect(GTK_WINDOW (window), "close-request", G_CALLBACK(close_request), NULL);
  gtk_window_present (GTK_WINDOW (window));
  init_config();
}


void save_file_callback(GtkFileDialog* dialog, GAsyncResult* res, gpointer data) {
  GFile* f = gtk_file_dialog_save_finish(dialog, res, NULL);
  char* p = g_file_get_path(f);
  save_file(p, kalender_view_get_list_store(KALENDER_VIEW(kalender_view)), task_view_get_list_store(TASK_VIEW(aufgaben_view)),
    project_view_get_list_store(PROJECT_VIEW(project_view)));
  config->data_file = p;
  g_object_unref(f);
}

void load_file_callback(GtkFileDialog* dialog, GAsyncResult* res, gpointer data) {
  GFile* f = gtk_file_dialog_open_finish(dialog, res, NULL);
  char* p = g_file_get_path(f);
  load_file(p, kalender_view_get_list_store(KALENDER_VIEW(kalender_view)), task_view_get_list_store(TASK_VIEW(aufgaben_view)),
    project_view_get_list_store(PROJECT_VIEW(project_view)));
  config->data_file = p;
  g_object_unref(f);
}

void save_file_click () {
  GtkFileDialog* dialog = gtk_file_dialog_new();
  gtk_file_dialog_save(dialog, GTK_WINDOW(window), NULL, (GAsyncReadyCallback)save_file_callback, NULL);
}

void load_file_click() {
  GtkFileDialog* dialog = gtk_file_dialog_new();
  gtk_file_dialog_open(dialog, GTK_WINDOW(window), NULL, (GAsyncReadyCallback)load_file_callback, NULL);
}

void menu_action_callback (GSimpleAction *action,
                            G_GNUC_UNUSED GVariant *parameter,
                            G_GNUC_UNUSED gpointer data) {

  const gchar * action_name = g_action_get_name ( G_ACTION (action) );

  if ( g_ascii_strcasecmp( action_name, "save" ) == 0 ) {
    save_file_click ();
  }
  if ( g_ascii_strcasecmp( action_name, "load" ) == 0 ) {
    load_file_click ();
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

