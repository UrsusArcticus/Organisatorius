#include "subscription_view.h"

struct _SubscriptionView {
	GtkBox parent_instance;
	GListStore *subscriptions;
};

G_DEFINE_TYPE(SubscriptionView, subscription_view, GTK_TYPE_BOX)

static void subscription_view_class_init(SubscriptionViewClass*) {}

static void setup_listitem(GtkSignalListItemFactory* factory, GtkListItem *list_item) {
	GtkWidget *label = gtk_label_new( "" );
	gtk_list_item_set_child( list_item, label );
}

static void bind_subscriptionname_listitem(GtkSignalListItemFactory* self, GtkListItem *list_item) {
  GtkWidget* label = gtk_list_item_get_child( list_item );
  OrganisatoriusSubscription* s = ORGANISATORIUS_SUBSCRIPTION(gtk_list_item_get_item(list_item));
  gtk_label_set_label(GTK_LABEL(label), organisatorius_subscription_get_title(s));
}

static void subscription_view_init(SubscriptionView *self) {
	self->subscriptions = g_list_store_new(ORGANISATORIUS_TYPE_SUBSCRIPTION);
	GtkMultiSelection* subscription_selection_model = gtk_multi_selection_new(G_LIST_MODEL(self->subscriptions));

	GtkWidget* subscription_view = gtk_column_view_new(GTK_SELECTION_MODEL(subscription_selection_model));

	GtkListItemFactory *title_factory = gtk_signal_list_item_factory_new();
	g_signal_connect(title_factory, "setup", G_CALLBACK(setup_listitem), NULL);
	g_signal_connect(title_factory, "bind", G_CALLBACK(bind_subscriptionname_listitem), NULL);

	GtkColumnViewColumn *title_column = gtk_column_view_column_new("Abonnement", title_factory);
	gtk_column_view_append_column(GTK_COLUMN_VIEW (subscription_view), title_column);

	gtk_box_append(GTK_BOX(self), subscription_view);
}

GtkWidget* subscription_view_new() {
	return GTK_WIDGET(g_object_new(SUBSCRIPTION_TYPE_VIEW, NULL));
}

GListStore* subscription_view_get_list_store(SubscriptionView *self) {
	return self->subscriptions;
}

