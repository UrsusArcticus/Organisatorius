#pragma once

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define ORGANISATORIUS_TYPE_LINK organisatorius_link_get_type()
G_DECLARE_FINAL_TYPE (OrganisatoriusLink, organisatorius_link, ORGANISATORIUS, LINK, GObject)

OrganisatoriusLink* organisatorius_link_new();

char* organisatorius_link_get_name(OrganisatoriusLink*);

void organisatorius_link_set_name(OrganisatoriusLink*, char*);

char* organisatorius_link_get_link(OrganisatoriusLink*);

void organisatorius_link_set_link(OrganisatoriusLink*, char*);

G_END_DECLS