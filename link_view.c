#include "link_view.h"
#include "link_window.h"

struct _LinkView {
	GtkBox parent_instance;
	GListStore *links;
	gboolean modified;
	GtkSingleSelection *selection_model;
	GtkWindow *window;
};

G_DEFINE_TYPE (LinkView, link_view, GTK_TYPE_BOX)

static void link_view_class_init(LinkViewClass *klass) {}

static void setup_listitem(GtkSignalListItemFactory* factory, GtkListItem *list_item) {
	GtkWidget *label = gtk_label_new( "" );
  	gtk_list_item_set_child( list_item, label );
}

static void bind_nameitem(GtkSignalListItemFactory*, GtkListItem *list_item) {
	GtkWidget* label = gtk_list_item_get_child( list_item );
	OrganisatoriusLink *l = ORGANISATORIUS_LINK(gtk_list_item_get_item(list_item));
	gtk_label_set_label(GTK_LABEL(label), organisatorius_link_get_name(l));
}

static void bind_linkitem(GtkSignalListItemFactory*, GtkListItem *list_item) {
	GtkWidget* label = gtk_list_item_get_child( list_item );
	OrganisatoriusLink *l = ORGANISATORIUS_LINK(gtk_list_item_get_item(list_item));
	gtk_label_set_label(GTK_LABEL(label), organisatorius_link_get_link(l));
}

static void new_link_clicked(GtkButton* button, gpointer d) {
	LinkView *self = LINK_VIEW(d);
	new_link(self);
}

static void setup_btn_item(GtkSignalListItemFactory*, GtkListItem *list_item) {
	GtkWidget *btn = gtk_link_button_new_with_label("", "Öffnen");
	gtk_list_item_set_child( list_item, btn );
}

static void bind_btn_item(GtkSignalListItemFactory*, GtkListItem *list_item) {
	GtkWidget* btn = gtk_list_item_get_child( list_item );
	OrganisatoriusLink *l = ORGANISATORIUS_LINK(gtk_list_item_get_item(list_item));
	gtk_link_button_set_uri(GTK_LINK_BUTTON(btn), organisatorius_link_get_link(l));
}

void link_view_init(LinkView *self) {
	gtk_orientable_set_orientation(GTK_ORIENTABLE(self), GTK_ORIENTATION_VERTICAL);
	GtkWidget *btn = gtk_button_new_with_label("Neuer Link");
	g_signal_connect(btn, "clicked", G_CALLBACK(new_link_clicked), self);
	gtk_box_append(GTK_BOX(self), btn);

	self->links = g_list_store_new(ORGANISATORIUS_TYPE_LINK);
	self->selection_model = gtk_single_selection_new(G_LIST_MODEL(self->links));

	GtkWidget *view = gtk_column_view_new(GTK_SELECTION_MODEL(self->selection_model));

	GtkListItemFactory *name_factory = gtk_signal_list_item_factory_new();
	g_signal_connect(name_factory, "setup", G_CALLBACK(setup_listitem), NULL);
	g_signal_connect(name_factory, "bind", G_CALLBACK(bind_nameitem), NULL);

	GtkColumnViewColumn *name_col = gtk_column_view_column_new("Name", name_factory);
	gtk_column_view_column_set_resizable(name_col, TRUE);
	gtk_column_view_append_column(GTK_COLUMN_VIEW(view), name_col);

	GtkListItemFactory *link_factory = gtk_signal_list_item_factory_new();
	g_signal_connect(link_factory, "setup", G_CALLBACK(setup_listitem), NULL);
	g_signal_connect(link_factory, "bind", G_CALLBACK(bind_linkitem), NULL);

	GtkColumnViewColumn *link_col = gtk_column_view_column_new("Link", link_factory);
	gtk_column_view_column_set_resizable(link_col, TRUE);
	gtk_column_view_append_column(GTK_COLUMN_VIEW(view), link_col);

	GtkListItemFactory *btn_factory = gtk_signal_list_item_factory_new();
	g_signal_connect(btn_factory, "setup", G_CALLBACK(setup_btn_item), NULL);
	g_signal_connect(btn_factory, "bind", G_CALLBACK(bind_btn_item), NULL);

	GtkColumnViewColumn *btn_col = gtk_column_view_column_new("", btn_factory);
	gtk_column_view_append_column(GTK_COLUMN_VIEW(view), btn_col);

	gtk_box_append(GTK_BOX(self), view);

	self->modified = FALSE;
}

GtkWidget* link_view_new(GtkWindow *window) {
	LinkView *instance = g_object_new(LINK_TYPE_VIEW, NULL);
	instance->window = window;
	return GTK_WIDGET(instance);
}

GListStore* link_view_get_list_store(LinkView *self) {
	return self->links;
}

gboolean link_view_is_modified(LinkView *self) {
	return self->modified;
}

void link_view_reset_modified(LinkView *self) {
	self->modified = FALSE;
}

void link_view_links_add(LinkView *self, OrganisatoriusLink *l) {
	g_list_store_append(self->links, l);
	self->modified = TRUE;
}
