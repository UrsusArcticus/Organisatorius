#include "subscription.h"

struct _OrganisatoriusSubscription {
	GObject parent_instance;
	char *title;
	float price;
	short billing_cycle; // 0 - Month, 1 - Year
};

G_DEFINE_TYPE (OrganisatoriusSubscription, organisatorius_subscription, G_TYPE_OBJECT)

static void organisatorius_subscription_init(OrganisatoriusSubscription*) {}

static void organisatorius_subscription_class_init(OrganisatoriusSubscriptionClass*) {}

OrganisatoriusSubscription* organisatorius_subscription_new(void) {
	return g_object_new(ORGANISATORIUS_TYPE_SUBSCRIPTION, NULL);
}

char* organisatorius_subscription_get_title(OrganisatoriusSubscription *self) {
	return self->title;
}

void organisatorius_subscription_set_title(OrganisatoriusSubscription *self, char* title) {
	self->title = title;
}

float organisatorius_subscription_get_price(OrganisatoriusSubscription *self) {
	return self->price;
}

void organisatorius_subscription_set_price(OrganisatoriusSubscription *self, float price) {
	self->price = price;
}

short organisatorius_subscription_get_billing_cycle(OrganisatoriusSubscription *self) {
	return self->billing_cycle;
}

void organisatorius_subscription_set_billing_cycle(OrganisatoriusSubscription *self, short billing_cycle) {
	self->billing_cycle = billing_cycle;
}