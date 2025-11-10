#include "backup.h"

struct _OrganisatoriusBackup {
	GObject parent_instance;
	char* title;
	char* source;
	char* target;
	GDateTime* last_done;
	gboolean dir; // Ordner oder Datei: TRUE - Ordner, FALSE - Datei
	short type; // 1 - Lokal kopieren, 2 - Hochladen (wird später mal implementiert, vorerst nur Typ 1)
	short mode; // 1 - Überschreiben, 2 - Inkremental
	gboolean compress; // FALSE - Nein, TRUE - Ja
};

G_DEFINE_TYPE (OrganisatoriusBackup, organisatorius_backup, G_TYPE_OBJECT)

static void organisatorius_backup_init(OrganisatoriusBackup *self) {}

static void organisatorius_backup_class_init(OrganisatoriusBackupClass *klass) {}

OrganisatoriusBackup* organisatorius_backup_new(void) {
	OrganisatoriusBackup *instance = g_object_new (ORGANISATORIUS_TYPE_BACKUP, NULL);
	instance->last_done = NULL;
	instance->dir = FALSE;
	instance->type = 1;
	instance->mode = 1;
	return instance;
}

void organisatorius_backup_set_title(OrganisatoriusBackup* self, char* title) {
	self->title = title;
}

char* organisatorius_backup_get_title(OrganisatoriusBackup* self) {
	return self->title;
}

void organisatorius_backup_set_source(OrganisatoriusBackup *self, char* source) {
	self->source = source;
}

char* organisatorius_backup_get_source(OrganisatoriusBackup* self) {
	return self->source;
}

void organisatorius_backup_set_target(OrganisatoriusBackup *self, char* target) {
	self->target = target;
}

char* organisatorius_backup_get_target(OrganisatoriusBackup *self) {
	return self->target;
}

void organisatorius_backup_set_last_done(OrganisatoriusBackup *self, GDateTime *date) {
	self->last_done = date;
}

GDateTime* organisatorius_backup_get_last_done(OrganisatoriusBackup *self) {
	return self->last_done;
}

void organisatorius_backup_set_dir(OrganisatoriusBackup *self, gboolean dir) {
	self->dir = dir;
}

gboolean organisatorius_backup_is_dir(OrganisatoriusBackup *self) {
	return self->dir;
}

void organisatorius_backup_set_backup_type(OrganisatoriusBackup *self, short type) {
	self->type = type;
}

short organisatorius_backup_get_backup_type(OrganisatoriusBackup *self) {
	return self->type;
}

void organisatorius_backup_set_mode(OrganisatoriusBackup *self, short mode) {
	self->mode = mode;
}

short organisatorius_backup_get_mode(OrganisatoriusBackup *self) {
	return self->mode;
}

gboolean organisatorius_backup_is_compress(OrganisatoriusBackup *self) {
	return self->compress;
}

void organisatorius_backup_set_compress(OrganisatoriusBackup *self, gboolean compress) {
	self->compress = compress;
}