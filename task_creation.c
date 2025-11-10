#include "task_creation.h"
#include "tools.h"

static GtkWidget *task_window;
static GtkWidget *task_title_widget;
static GtkWidget *task_description_view;

static void ok_click(GtkButton *button, gpointer* view) {
  GtkEntryBuffer* title_buffer = gtk_entry_get_buffer(GTK_ENTRY (task_title_widget));
  const char* title_buffer_text = gtk_entry_buffer_get_text(title_buffer);
  char* title = organisatorius_copy_string ((char*)title_buffer_text);

  GtkTextBuffer *desc_buffer = gtk_text_view_get_buffer (GTK_TEXT_VIEW (task_description_view));
  GtkTextIter start, end;
  gtk_text_buffer_get_bounds (desc_buffer, &start, &end);
  char* description = gtk_text_buffer_get_text (desc_buffer, &start, &end, TRUE);

  OrganisatoriusTask* t = organisatorius_task_new();
  organisatorius_task_set_name(t, title);
  organisatorius_task_set_description(t, description);
  task_view_tasks_add(TASK_VIEW(view), t);

  gtk_window_close (GTK_WINDOW (task_window));
  gtk_window_destroy (GTK_WINDOW (task_window));
}

void show_new_task_window(TaskView *view) {
  GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
  task_window = gtk_window_new();
  gtk_window_set_title(GTK_WINDOW(task_window), "Neue Aufgabe");
  GtkWidget* label_title = gtk_label_new("Titel");
  task_title_widget = gtk_entry_new();
  task_description_view = gtk_text_view_new();
  GtkWidget* frame = gtk_frame_new("Beschreibung");
  gtk_frame_set_child(GTK_FRAME(frame), task_description_view);
  gtk_widget_set_size_request(frame, 300, 200);
  gtk_window_set_default_size (GTK_WINDOW (task_window), 300, 400);
  gtk_box_append(GTK_BOX(box), label_title);
  gtk_box_append(GTK_BOX(box), task_title_widget);
  gtk_box_append(GTK_BOX(box), frame);
  GtkWidget *button_ok = gtk_button_new();
  gtk_box_append(GTK_BOX(box), button_ok);
  gtk_button_set_label(GTK_BUTTON (button_ok), "OK");
  g_signal_connect(button_ok, "clicked", G_CALLBACK(ok_click), view);
  gtk_window_set_child(GTK_WINDOW(task_window), box);
  gtk_window_present(GTK_WINDOW (task_window));
}