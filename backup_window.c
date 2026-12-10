#include "backup_window.h"
#include "file_selector.h"

GtkWidget *title;
GtkWidget *source;


void show_new_backup_window(BackupView *view) {
	GtkWidget *backup_window = gtk_window_new();
	gtk_window_set_title(GTK_WINDOW(backup_window), "Neues Backup");
	GtkBox* box = GTK_BOX(gtk_box_new(GTK_ORIENTATION_VERTICAL, 15));
	title = gtk_entry_new();
	gtk_box_append(box, gtk_label_new("Backupname"));
	gtk_box_append(box, title);
	gtk_box_append(box, gtk_label_new("Quelle"));
	source = file_selector_new(FALSE);
	gtk_box_append(box, source);
	gtk_box_append(box, gtk_label_new("Zielverzeichnis"));

	gtk_window_set_default_size (GTK_WINDOW (backup_window), 500, 400);
  	gtk_window_set_child(GTK_WINDOW(backup_window), GTK_WIDGET(box));
  	gtk_window_present(GTK_WINDOW (backup_window));
}