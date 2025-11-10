#include "project_creation.h"
#include "tools.h"

static GtkWidget *project_window;
static GtkWidget *project_name_widget;
static GtkWidget *project_description_view;
static GtkWidget *project_priority_widget;
static GtkWidget *project_scale_widget;


static void ok_click(GtkButton *button, gpointer* view) {
	gtk_window_close (GTK_WINDOW (project_window));
 	gtk_window_destroy (GTK_WINDOW (project_window));

 	OrganisatoriusProject *project = organisatorius_project_new();

	GtkEntryBuffer* name_buffer = gtk_entry_get_buffer(GTK_ENTRY (project_name_widget));
  	const char* name_buffer_text = gtk_entry_buffer_get_text(name_buffer);
  	char* name = organisatorius_copy_string ((char*)name_buffer_text);

  	GtkTextBuffer *desc_buffer = gtk_text_view_get_buffer (GTK_TEXT_VIEW (project_description_view));
  	GtkTextIter start, end;
  	gtk_text_buffer_get_bounds (desc_buffer, &start, &end);
  	char* description = gtk_text_buffer_get_text (desc_buffer, &start, &end, TRUE);

  	guint priority = gtk_drop_down_get_selected(GTK_DROP_DOWN(project_priority_widget));
  	guint scale = gtk_drop_down_get_selected(GTK_DROP_DOWN(project_scale_widget));
  	priority += 1;
  	scale += 1;

  	organisatorius_project_set_name(project, name);
  	organisatorius_project_set_description(project, description);
  	organisatorius_project_set_priority(project, (char)priority);
  	organisatorius_project_set_scale(project, (char)scale);
  	organisatorius_project_set_creation_date(project, organisatorius_get_date_today());
	project_view_projects_add(PROJECT_VIEW(view), project);
}

void show_new_project_window(ProjectView *view) {
	project_window = gtk_window_new();
	gtk_window_set_title(GTK_WINDOW(project_window), "Neues Projekt");
	GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
	GtkWidget *label = gtk_label_new("Projektname");
	gtk_box_append(GTK_BOX(box), label);

	project_name_widget = gtk_entry_new();
	gtk_box_append(GTK_BOX(box), project_name_widget);

	project_description_view = gtk_text_view_new();
	gtk_box_append(GTK_BOX(box), project_description_view);

	label = gtk_label_new("Priorität");
	gtk_box_append(GTK_BOX(box), label);

	const char *priority_list[4] = {"1 - Hoch", "2 - Mittel", "3 - Gering", NULL};
	project_priority_widget = gtk_drop_down_new_from_strings(priority_list);
	gtk_box_append(GTK_BOX(box), project_priority_widget);

	label = gtk_label_new("Größe");
	gtk_box_append(GTK_BOX(box), label);

	const char *scale_list[4] = {"1 - Umfangreich", "2 - Mittel", "3 - Klein", NULL};
	project_scale_widget = gtk_drop_down_new_from_strings(scale_list);
	gtk_box_append(GTK_BOX(box), project_scale_widget);

	GtkWidget *ok_button = gtk_button_new_with_label("OK");
	gtk_box_append(GTK_BOX(box), ok_button);
	g_signal_connect(ok_button, "clicked", G_CALLBACK(ok_click), view);

	gtk_window_set_default_size (GTK_WINDOW(project_window), 500, 400);
  	gtk_window_set_child(GTK_WINDOW(project_window), box);
  	gtk_window_present(GTK_WINDOW (project_window));
}
