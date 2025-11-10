#pragma once

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define ORGANISATORIUS_TYPE_SUBSCRIPTION organisatorius_subscription_get_type()
G_DECLARE_FINAL_TYPE (OrganisatoriusSubscription, organisatorius_subscription, ORGANISATORIUS, SUBSCRIPTION, GObject)

OrganisatoriusSubscription* organisatorius_subscription_new(void);

char* organisatorius_subscription_get_title(OrganisatoriusSubscription*);

void organisatorius_subscription_set_title(OrganisatoriusSubscription*, char*);

float organisatorius_subscription_get_price(OrganisatoriusSubscription*);

void organisatorius_subscription_set_price(OrganisatoriusSubscription*, float);

short organisatorius_subscription_get_billing_cycle(OrganisatoriusSubscription*);

void organisatorius_subscription_set_billing_cycle(OrganisatoriusSubscription*, short);

G_END_DECLS