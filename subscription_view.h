#pragma once

#include "subscription.h"

G_BEGIN_DECLS

#define SUBSCRIPTION_TYPE_VIEW subscription_view_get_type()
G_DECLARE_FINAL_TYPE(SubscriptionView, subscription_view, SUBSCRIPTION, VIEW, GtkBox)

GtkWidget* subscription_view_new();

GListStore* subscription_view_get_list_store(SubscriptionView*);

G_END_DECLS