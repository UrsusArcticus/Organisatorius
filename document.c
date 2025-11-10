#include "document.h"

struct _OrganisatoriusDocument {
	GObject parent_instance;
	char* title;
	char* content;
};

G_DEFINE_TYPE (OrganisatoriusDocument, organisatorius_document, G_TYPE_OBJECT)

static void organisatorius_document_init(OrganisatoriusDocument *self) {}

static void organisatorius_document_class_init(OrganisatoriusDocumentClass *klass) {}

OrganisatoriusDocument* organisatorius_document_new(void) {
	return g_object_new (ORGANISATORIUS_TYPE_DOCUMENT, NULL);
}

void organisatorius_document_set_title(OrganisatoriusDocument *self, char* title) {
	self->title = title;
}

char* organisatorius_document_get_title(OrganisatoriusDocument *self) {
	self->title;
}