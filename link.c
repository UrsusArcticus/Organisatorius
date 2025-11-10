#include "link.h"

struct _OrganisatoriusLink {
	GObject parent_instance;
	char* name;
	char* link;
	int typ;

};

G_DEFINE_TYPE (OrganisatoriusLink, organisatorius_link, G_TYPE_OBJECT)

static void organisatorius_link_init(OrganisatoriusLink *self) {}

static void organisatorius_link_class_init(OrganisatoriusLinkClass *klass) {}

OrganisatoriusLink* organisatorius_link_new() {
	return g_object_new (ORGANISATORIUS_TYPE_LINK, NULL);
}

char* organisatorius_link_get_name(OrganisatoriusLink *self) {
	return self->name;
}

void organisatorius_link_set_name(OrganisatoriusLink *self, char* name) {
	self->name = name;
}

char* organisatorius_link_get_link(OrganisatoriusLink *self) {
	return self->link;
}

void organisatorius_link_set_link(OrganisatoriusLink *self, char* link) {
	self->link = link;
}
