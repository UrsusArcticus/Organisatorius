#include "file_selector.h"

struct _FileSelector {
	GtkBox parent_instance;

	GtkEntry* field;
	GtkButton* select_button;
	short mode; // 0 - File, 1 - Directory, 2 - Display choose option for user
};

G_DEFINE_TYPE (FileSelector, file_selector, GTK_TYPE_BOX)

static void file_selector_class_init(FileSelectorClass*) {}

static void select_file(GtkButton* button, gpointer d) {
	g_print("test");
}

static void file_selector_init(FileSelector *instance) {
	gtk_orientable_set_orientation(GTK_ORIENTABLE(instance), GTK_ORIENTATION_HORIZONTAL);

	instance->field = GTK_ENTRY(gtk_entry_new());
	gtk_box_append(GTK_BOX(instance), GTK_WIDGET(instance->field));

	instance->select_button = GTK_BUTTON(gtk_button_new_with_label("Auswählen"));
	g_signal_connect(instance->select_button, "clicked", G_CALLBACK(select_file), instance);
	gtk_box_append(GTK_BOX(instance), GTK_WIDGET(instance->select_button));

}

GtkWidget* file_selector_new(gboolean select_folder) {
	FileSelector* instance = g_object_new(FILE_TYPE_SELECTOR, NULL);
	instance->mode = select_folder ? 1 : 0;
	return GTK_WIDGET(instance);
}