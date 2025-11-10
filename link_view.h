#pragma once

#include "link.h"

G_BEGIN_DECLS

#define LINK_TYPE_VIEW link_view_get_type()
G_DECLARE_FINAL_TYPE(LinkView, link_view, LINK, VIEW, GtkBox)

GtkWidget* link_view_new(GtkWindow*);

GListStore* link_view_get_list_store(LinkView *self);

gboolean link_view_is_modified(LinkView *self);

void link_view_reset_modified(LinkView *self);

void link_view_links_add(LinkView*, OrganisatoriusLink*);

G_END_DECLS
