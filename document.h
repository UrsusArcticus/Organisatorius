#pragma once

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define ORGANISATORIUS_TYPE_DOCUMENT organisatorius_document_get_type()
G_DECLARE_FINAL_TYPE (OrganisatoriusDocument, organisatorius_document, ORGANISATORIUS, DOCUMENT, GObject)

OrganisatoriusDocument* organisatorius_document_new(void);
void organisatorius_document_set_title(OrganisatoriusDocument*, char* title);
char* organisatorius_document_get_title(OrganisatoriusDocument*);

G_END_DECLS