#pragma once

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define DOCUMENT_TYPE_VIEW document_view_get_type()
G_DECLARE_FINAL_TYPE(DocumentView, document_view, DOCUMENT, VIEW, GtkBox)

GtkWidget* document_view_new();

G_END_DECLS