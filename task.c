#include "task.h"
#include "tools.h"

struct _OrganisatoriusTask {
	GObject parent_instance;
	char* name;
	char* description;
	int status;
};

enum {
	PROP_STATUS = 1,
	PROP_STATUS_AS_STRING = 2,
	PROP_DESCRIPTION_FL = 3,
	N_PROPS
};

static GParamSpec *obj_props[N_PROPS]; 

G_DEFINE_TYPE (OrganisatoriusTask, organisatorius_task, G_TYPE_OBJECT)

static void organisatorius_task_init(OrganisatoriusTask *self) {
	self->status = 0;
}

static void organisatorius_task_set_property(GObject *gobject, guint prop_id, const GValue *value, GParamSpec *pspec) {
	OrganisatoriusTask *self = ORGANISATORIUS_TASK(gobject);
	switch (prop_id) {
	case PROP_STATUS:
		self->status = g_value_get_int(value);
		g_object_notify_by_pspec(G_OBJECT (self), obj_props[PROP_STATUS_AS_STRING]);
		break;
	}
}

static void organisatorius_task_get_property(GObject *gobject, guint prop_id, GValue *value, GParamSpec *pspec) {
	OrganisatoriusTask *self = ORGANISATORIUS_TASK(gobject);
	switch (prop_id) {
	case PROP_STATUS:
		g_value_set_int(value, self->status);
		break;
	case PROP_STATUS_AS_STRING:
		g_value_set_string (value, organisatorius_task_get_status_as_string(self));
		break;
	case PROP_DESCRIPTION_FL:
		g_value_set_string (value, organisatorius_copy_first_line(self->description));
	}
}

static void organisatorius_task_class_init(OrganisatoriusTaskClass *klass) {
	obj_props[PROP_STATUS] = g_param_spec_int("status", NULL, NULL, 0, 3, 0, G_PARAM_READWRITE);
	obj_props[PROP_STATUS_AS_STRING] = g_param_spec_string ("status-as-string", NULL, NULL, NULL, G_PARAM_READABLE);
	obj_props[PROP_DESCRIPTION_FL] = g_param_spec_string ("description-fl", NULL, NULL, NULL, G_PARAM_READABLE);
	G_OBJECT_CLASS (klass)->set_property = organisatorius_task_set_property;
	G_OBJECT_CLASS (klass)->get_property = organisatorius_task_get_property;
	g_object_class_install_properties(G_OBJECT_CLASS (klass), N_PROPS, obj_props);
}

OrganisatoriusTask* organisatorius_task_new(void) {
	return g_object_new (ORGANISATORIUS_TYPE_TASK, NULL);
}

char* organisatorius_task_get_name(OrganisatoriusTask* self) {
	return self->name;
}

char* organisatorius_task_get_description(OrganisatoriusTask* self) {
	return self->description;
}

int organisatorius_task_get_status (OrganisatoriusTask* self) {
	return self->status;
}

void organisatorius_task_set_name(OrganisatoriusTask *self, char* name) {
	self->name = name;
}

void organisatorius_task_set_description(OrganisatoriusTask *self, char* description) {
	self->description = description;
}

void organisatorius_task_set_status (OrganisatoriusTask* self, int status) {
	self->status = status;
	g_object_notify_by_pspec(G_OBJECT (self), obj_props[PROP_STATUS]);
	g_object_notify_by_pspec(G_OBJECT (self), obj_props[PROP_STATUS_AS_STRING]);
}

char* organisatorius_task_get_status_as_string(OrganisatoriusTask* self) {
	if ( self->status == 0 ) {
		return "Offen";
	}
	if ( self->status == 1 ) {
		return "in Bearbeitung";
	}
	if ( self->status == 2 ) {
		return "Erledigt";
	}
	if ( self->status == 3 ) {
		return "Abgebrochen";
	}
	if ( self->status == 4) {
		return "Verworfen";
	}
	return "Unbekannter Status";
}

char* organisatorius_task_get_description_fl(OrganisatoriusTask* self) {
	if (self->description == NULL || strlen(self->description) == .0) {
		return "";
	}
	return organisatorius_copy_first_line(self->description);
}