#pragma once

#include <gtk/gtk.h>

G_BEGIN_DECLS

#define ORGANISATORIUS_TYPE_BACKUP organisatorius_backup_get_type()
G_DECLARE_FINAL_TYPE (OrganisatoriusBackup, organisatorius_backup, ORGANISATORIUS, BACKUP, GObject)

OrganisatoriusBackup* organisatorius_backup_new(void);
void organisatorius_backup_set_title(OrganisatoriusBackup*, char* title);
char* organisatorius_backup_get_title(OrganisatoriusBackup*);
void organisatorius_backup_set_source(OrganisatoriusBackup*, char* file);
char* organisatorius_backup_get_source(OrganisatoriusBackup*);
void organisatorius_backup_set_target(OrganisatoriusBackup*, char* target);
char* organisatorius_backup_get_target(OrganisatoriusBackup*);
void organisatorius_backup_set_last_done(OrganisatoriusBackup*, GDateTime*);
GDateTime* organisatorius_backup_get_last_done(OrganisatoriusBackup*);
void organisatorius_backup_set_dir(OrganisatoriusBackup*, gboolean);
gboolean organisatorius_backup_is_dir(OrganisatoriusBackup*);
void organisatorius_backup_set_backup_type(OrganisatoriusBackup*, short);
short organisatorius_backup_get_backup_type(OrganisatoriusBackup*);
void organisatorius_backup_set_mode(OrganisatoriusBackup*, short);
short organisatorius_backup_get_mode(OrganisatoriusBackup*);
gboolean organisatorius_backup_is_compress(OrganisatoriusBackup*);
void organisatorius_backup_set_compress(OrganisatoriusBackup*, gboolean);

G_END_DECLS