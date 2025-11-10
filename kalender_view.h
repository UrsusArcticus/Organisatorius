#pragma once

#include "termin.h"

G_BEGIN_DECLS

#define KALENDER_TYPE_VIEW kalender_view_get_type()
G_DECLARE_FINAL_TYPE(KalenderView, kalender_view, KALENDER, VIEW, GtkBox)

GtkWidget* kalender_view_new(GtkWindow*);

GListStore* kalender_view_get_list_store(KalenderView*);

gboolean kalender_view_is_modified(KalenderView*);

void kalender_view_reset_modified(KalenderView*);

void kalender_view_termin_add(KalenderView*, OrganisatoriusTermin*);

G_END_DECLS