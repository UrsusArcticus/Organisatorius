#include "task.h"
#include "file.h"
#include "tools.h"
#include "config.h"
#include "kalender_view.h"
#include "task_view.h"
#include "project_view.h"
#include "link_view.h"
#include "backup_view.h"
#include "subscription_view.h"
#include "document_view.h"
#include "icon_install.h"

Config *config = NULL;
GtkApplication *app;
GtkWidget *window;

GtkWidget *kalender_view;
GtkWidget *project_view;
GtkWidget *aufgaben_view;
GtkWidget *link_view;
GtkWidget *backup_view;
GtkWidget *subscription_view;
GtkWidget *document_view;

gboolean close_after_save = FALSE;

void save_file_click();

gboolean check_if_modified() {
  if (kalender_view_is_modified(KALENDER_VIEW(kalender_view)) || task_view_is_modified(TASK_VIEW(aufgaben_view))
    || project_view_is_modified(PROJECT_VIEW(project_view)) || link_view_is_modified(LINK_VIEW(link_view))) {
    return TRUE;
  } else {
    return FALSE;
  }
}

void init_config() {
  config = load_config();
  if (config == NULL) {
    config = create_empty_config();
    return;
  }
  gtk_window_set_default_size(GTK_WINDOW(window), config->window_width, config->window_height);
  load_file(config->data_file, kalender_view_get_list_store(KALENDER_VIEW(kalender_view)), task_view_get_list_store(TASK_VIEW(aufgaben_view)),
    project_view_get_list_store(PROJECT_VIEW(project_view)), link_view_get_list_store(LINK_VIEW(link_view)),
    backup_view_get_list_store(BACKUP_VIEW(backup_view)), subscription_view_get_list_store(SUBSCRIPTION_VIEW(subscription_view)));
}

void save_dlg_finish(GObject* source_object, GAsyncResult* res, gpointer data) {
  int r = gtk_alert_dialog_choose_finish(GTK_ALERT_DIALOG(source_object), res, NULL); // 0 = Ja, 1 = Nein
  if ( r == 0 ) {
    if ( config->data_file != NULL ) {
      save_file(config->data_file, kalender_view_get_list_store(KALENDER_VIEW(kalender_view)), task_view_get_list_store(TASK_VIEW(aufgaben_view)),
        project_view_get_list_store(PROJECT_VIEW(project_view)), link_view_get_list_store(LINK_VIEW(link_view)),
        backup_view_get_list_store(BACKUP_VIEW(backup_view)), subscription_view_get_list_store(SUBSCRIPTION_VIEW(subscription_view)));
      g_application_quit(G_APPLICATION(app));
    } else {
      close_after_save = TRUE;
      save_file_click();
    }
  }
  else {
    g_application_quit(G_APPLICATION(app));
  }
}

gboolean close_request(GtkWindow* self, gpointer user_data) {
  gboolean res = FALSE;
  if (check_if_modified()) {
    GtkAlertDialog *dlg = gtk_alert_dialog_new("Sollen die Änderugen an den Daten gespeichert werden?");
    const char *btns[3] = {"Ja", "Nein", NULL};
    gtk_alert_dialog_set_buttons(dlg, btns);
    gtk_alert_dialog_choose(dlg, self, NULL, save_dlg_finish, NULL);
    res = TRUE;
  }
  config->window_width = gtk_widget_get_width(window);
  config->window_height = gtk_widget_get_height(window);
  save_config(config);
  return res;
}

static void activate(GtkApplication *app, gpointer user_data) {
  GtkWidget *pages;
  GtkWidget *kalender_label;
  GtkWidget *aufgaben_label;
  GtkWidget *project_label;
  GtkWidget *link_label;
  GtkWidget *backup_label;
  GtkWidget *subscription_label;
  GtkWidget *document_label;
  window = gtk_application_window_new (app);
  gtk_window_set_title (GTK_WINDOW (window), "Organisatorius");
  gtk_window_set_default_size (GTK_WINDOW (window), 600, 400);

  kalender_label = gtk_label_new("Kalender");
  kalender_view = kalender_view_new(GTK_WINDOW (window));

  aufgaben_label = gtk_label_new("Aufgaben");
  aufgaben_view = task_view_new(GTK_WINDOW (window));

  project_label = gtk_label_new("Projekte");
  project_view = project_view_new(GTK_WINDOW (window));

  link_label = gtk_label_new("Links");
  link_view = link_view_new(GTK_WINDOW(window));

  backup_label = gtk_label_new("Backup");
  backup_view = backup_view_new(GTK_WINDOW(window));

  subscription_label = gtk_label_new("Abonnements");
  subscription_view = subscription_view_new(/*GTK_WINDOW(window)*/);

  document_label = gtk_label_new("Dokumente");
  document_view = document_view_new();
  
  pages = gtk_notebook_new();
  gtk_notebook_append_page(GTK_NOTEBOOK (pages), kalender_view, kalender_label);
  gtk_notebook_append_page(GTK_NOTEBOOK (pages), aufgaben_view, aufgaben_label);
  gtk_notebook_append_page(GTK_NOTEBOOK (pages), project_view, project_label);
  gtk_notebook_append_page(GTK_NOTEBOOK (pages), link_view, link_label);
  gtk_notebook_append_page(GTK_NOTEBOOK (pages), backup_view, backup_label);
  gtk_notebook_append_page(GTK_NOTEBOOK (pages), subscription_view, subscription_label);
  gtk_notebook_append_page(GTK_NOTEBOOK (pages), document_view, document_label);

  gtk_window_set_child(GTK_WINDOW (window), pages);

  gtk_application_window_set_show_menubar(GTK_APPLICATION_WINDOW (window), TRUE);
  GtkIconTheme *theme = gtk_icon_theme_get_for_display (gdk_display_get_default ());
  gtk_icon_theme_add_resource_path (theme, "/org/organisatorius/Icons/");
  gtk_window_set_icon_name(GTK_WINDOW (window), "icon");
  g_signal_connect(GTK_WINDOW (window), "close-request", G_CALLBACK(close_request), NULL);
  gtk_window_present (GTK_WINDOW (window));
  init_config();
}

void reset_data_modified() {
  kalender_view_reset_modified(KALENDER_VIEW(kalender_view));
  task_view_reset_modified(TASK_VIEW(aufgaben_view));
  project_view_reset_modified(PROJECT_VIEW(project_view));
}

void save_file_callback(GtkFileDialog* dialog, GAsyncResult* res, gpointer data) {
  GFile* f = gtk_file_dialog_save_finish(dialog, res, NULL);
  char* p = g_file_get_path(f);
  save_file(p, kalender_view_get_list_store(KALENDER_VIEW(kalender_view)), task_view_get_list_store(TASK_VIEW(aufgaben_view)),
    project_view_get_list_store(PROJECT_VIEW(project_view)), link_view_get_list_store(LINK_VIEW(link_view)),
    backup_view_get_list_store(BACKUP_VIEW(backup_view)), subscription_view_get_list_store(SUBSCRIPTION_VIEW(subscription_view)));
  reset_data_modified();
  config->data_file = p;
  g_object_unref(f);
  if (close_after_save == TRUE) {
    g_application_quit(G_APPLICATION(app));
  }
}

void load_file_callback(GtkFileDialog* dialog, GAsyncResult* res, gpointer data) {
  GFile* f = gtk_file_dialog_open_finish(dialog, res, NULL);
  char* p = g_file_get_path(f);
  load_file(p, kalender_view_get_list_store(KALENDER_VIEW(kalender_view)), task_view_get_list_store(TASK_VIEW(aufgaben_view)),
    project_view_get_list_store(PROJECT_VIEW(project_view)), link_view_get_list_store(LINK_VIEW(link_view)),
    backup_view_get_list_store(BACKUP_VIEW(backup_view)), subscription_view_get_list_store(SUBSCRIPTION_VIEW(subscription_view)));
  reset_data_modified();
  config->data_file = p;
  g_object_unref(f);
}

void save_file_click () {
  
}

void save_file_as_click () {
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
  if ( g_ascii_strcasecmp( action_name, "save_as" ) == 0 ) {
    save_file_as_click ();
  }
  if ( g_ascii_strcasecmp( action_name, "load" ) == 0 ) {
    load_file_click ();
  }
}

void startup (GtkApplication *app) {

  const GActionEntry menu_actions[] = {
    { "save", menu_action_callback, NULL, NULL, NULL, { 0, 0, 0 } },
    { "save_as", menu_action_callback,  NULL, NULL, NULL, { 0, 0, 0 }},
    { "load", menu_action_callback, NULL, NULL, NULL, { 0, 0, 0 } },
  };

  g_action_map_add_action_entries ( G_ACTION_MAP (app), menu_actions, G_N_ELEMENTS (menu_actions), app);

  GMenu * app_menu, * file_menu;
  GMenuItem *menu_item;

  file_menu = g_menu_new();
  g_menu_append ( file_menu, "Speichern", "app.save" );
  g_menu_append ( file_menu, "Speichern unter", "app.save_as");
  g_menu_append ( file_menu, "Laden", "app.load" );
  //g_menu_append ( file_menu, "Testen", "app.test");
  app_menu = g_menu_new();
  g_menu_append_submenu(app_menu, "Datei", G_MENU_MODEL(file_menu));
  gtk_application_set_menubar(app, G_MENU_MODEL(app_menu));
  g_object_unref(file_menu);
  g_object_unref(app_menu);
}

int main (int argc, char **argv) {
  int status;
  app_icon_install(argv[0]);
  app = gtk_application_new ("org.organisatorius", G_APPLICATION_DEFAULT_FLAGS);
  g_signal_connect (app, "startup", G_CALLBACK (startup), NULL);
  g_signal_connect (app, "activate", G_CALLBACK (activate), NULL);
  status = g_application_run (G_APPLICATION (app), argc, argv);
  g_object_unref (app);

  return status;
}

