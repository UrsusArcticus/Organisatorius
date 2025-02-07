#pragma once

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define KALENDER_TYPE_VIEW kalender_view_get_type()
G_DECLARE_FINAL_TYPE(KalenderView, kalender_view, KALENDER, VIEW, GtkBox)

GtkWidget* kalender_view_new();

GListStore* kalender_view_get_list_store(KalenderView*);

G_END_DECLS