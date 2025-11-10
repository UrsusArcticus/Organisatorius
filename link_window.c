#include "link_window.h"
#include "tools.h"

GtkWidget *link_window;
GtkWidget *name_widget;
GtkWidget *link_widget;


void neww_link_clicked(GtkButton *btn, gpointer d) {
	LinkView *view = LINK_VIEW(d);
	OrganisatoriusLink *l = organisatorius_link_new();
	organisatorius_link_set_name(l, organisatorius_copy_string(gtk_entry_buffer_get_text(gtk_entry_get_buffer(GTK_ENTRY (name_widget)))));
	organisatorius_link_set_link(l, organisatorius_copy_string(gtk_entry_buffer_get_text(gtk_entry_get_buffer(GTK_ENTRY (link_widget)))));
	link_view_links_add(view, l);
	gtk_window_close(GTK_WINDOW(link_window));
}

void new_link(LinkView *link_view) {
	link_window = gtk_window_new();
	gtk_window_set_title(GTK_WINDOW(link_window), "Link anlegen");
	GtkWidget *container = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
	GtkWidget *label_name = gtk_label_new("Name");
	gtk_box_append(GTK_BOX(container), label_name);
	name_widget = gtk_entry_new();
	gtk_box_append(GTK_BOX(container), name_widget);
	GtkWidget *label_link = gtk_label_new("Link");
	gtk_box_append(GTK_BOX(container), label_link);
	link_widget = gtk_entry_new();
	gtk_box_append(GTK_BOX(container), link_widget);
	GtkWidget *btn = gtk_button_new_with_label("OK");
	g_signal_connect(btn, "clicked", G_CALLBACK(neww_link_clicked), link_view);
	gtk_box_append(GTK_BOX(container), btn);
	gtk_window_set_child(GTK_WINDOW(link_window), container);
	gtk_window_present(GTK_WINDOW (link_window));
}