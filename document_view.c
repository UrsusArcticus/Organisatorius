#include "document_view.h"

struct _DocumentView {
	GtkBox parent_instance;

	GListStore *documents;
};

G_DEFINE_TYPE (DocumentView, document_view, GTK_TYPE_BOX)

static void document_view_init(DocumentView*) {}

static void document_view_class_init(DocumentViewClass*) {}

GtkWidget* document_view_new() {
	return GTK_WIDGET(g_object_new(DOCUMENT_TYPE_VIEW, NULL));
}