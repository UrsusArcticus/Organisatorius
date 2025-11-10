#include "file.h"
#include "termin.h"
#include "task.h"
#include "project.h"
#include "link.h"
#include "backup.h"
#include "subscription.h"
#include "tools.h"
#include "cJSON/cJSON.h"

void load_file (char* file,
                GListStore* kalender_store,
                GListStore* tasks_store,
                GListStore *projects_store,
                GListStore *link_store,
                GListStore *backup_store,
                GListStore *subscription_store) {
  FILE *f;
  if ((f = fopen (file, "r")) == NULL) {
    return;
  }
  fseek (f, 0, SEEK_END);
  long size = ftell (f);
  fseek (f, 0, SEEK_SET);
  char file_content [size];
  fread (file_content, 1, size, f);
  fclose (f);
  cJSON *kData = cJSON_Parse (file_content);
  cJSON *termine = cJSON_GetObjectItemCaseSensitive (kData, "termine");
  cJSON *t = NULL;
  cJSON_ArrayForEach(t, termine) {
    OrganisatoriusTermin * termin = organisatorius_termin_new();
    cJSON* betreff = cJSON_GetObjectItemCaseSensitive(t, "betreff");
    organisatorius_termin_set_betreff(termin, organisatorius_copy_string(betreff->valuestring));
    cJSON* zeit = cJSON_GetObjectItemCaseSensitive(t, "time");
    organisatorius_termin_set_time(termin, g_date_time_new_from_iso8601(zeit->valuestring, NULL));
    cJSON* dauer = cJSON_GetObjectItemCaseSensitive(t, "dauer");
    organisatorius_termin_set_dauer(termin, dauer->valueint);
    cJSON* info = cJSON_GetObjectItemCaseSensitive(t, "info");
    organisatorius_termin_set_info(termin, organisatorius_copy_string(info->valuestring));
    cJSON* mehrtaegig = cJSON_GetObjectItemCaseSensitive(t, "mehrtaegig");
    organisatorius_termin_set_mehrtaegig(termin, mehrtaegig->valueint ? TRUE : FALSE);
    if ( mehrtaegig->valueint > 0 ) {
      cJSON* tage = cJSON_GetObjectItemCaseSensitive(t, "tage");
      organisatorius_termin_set_tage(termin, tage->valueint);
    }
    g_list_store_append (kalender_store, termin);
  }
  cJSON *tasks = cJSON_GetObjectItemCaseSensitive (kData, "tasks");
  cJSON *ftask = NULL;
  cJSON_ArrayForEach(ftask, tasks) {
    OrganisatoriusTask* task = organisatorius_task_new();
    cJSON* task_name = cJSON_GetObjectItemCaseSensitive (ftask, "name");
    organisatorius_task_set_name(task, organisatorius_copy_string(task_name->valuestring));
    cJSON* task_description = cJSON_GetObjectItemCaseSensitive (ftask, "description");
    organisatorius_task_set_description(task, organisatorius_copy_string(task_description->valuestring));
    cJSON* task_status = cJSON_GetObjectItemCaseSensitive (ftask, "status");
    organisatorius_task_set_status (task, task_status->valueint);
    g_list_store_append (tasks_store, task);
  }

  cJSON *projects = cJSON_GetObjectItemCaseSensitive(kData, "projects");
  cJSON *fProject = NULL;
  cJSON_ArrayForEach(fProject, projects) {
    OrganisatoriusProject *project = organisatorius_project_new();
    cJSON *project_name = cJSON_GetObjectItemCaseSensitive(fProject, "name");
    organisatorius_project_set_name(project, organisatorius_copy_string(project_name->valuestring));
    cJSON *project_description = cJSON_GetObjectItemCaseSensitive(fProject, "description");
    organisatorius_project_set_description(project, organisatorius_copy_string(project_description->valuestring));
    cJSON *project_priority = cJSON_GetObjectItemCaseSensitive(fProject, "priority");
    organisatorius_project_set_priority(project, project_priority->valueint);
    cJSON *project_scale = cJSON_GetObjectItemCaseSensitive(fProject, "scale");
    organisatorius_project_set_scale(project, project_scale->valueint);
    g_list_store_append(projects_store, project);
  }

  cJSON *links = cJSON_GetObjectItemCaseSensitive(kData, "links");
  cJSON *fLink = NULL;
  cJSON_ArrayForEach(fLink, links) {
    OrganisatoriusLink *link = organisatorius_link_new();
    cJSON *link_name = cJSON_GetObjectItemCaseSensitive(fLink, "name");
    organisatorius_link_set_name(link, organisatorius_copy_string(link_name->valuestring));
    cJSON *link_link = cJSON_GetObjectItemCaseSensitive(fLink, "link");
    organisatorius_link_set_link(link, organisatorius_copy_string(link_link->valuestring));
    g_list_store_append(link_store, link);
  }

  cJSON *backups = cJSON_GetObjectItemCaseSensitive(kData, "backups");
  cJSON *fBackup = NULL;
  cJSON_ArrayForEach(fBackup, backups) {
    OrganisatoriusBackup *backup = organisatorius_backup_new();
    cJSON *backup_title = cJSON_GetObjectItemCaseSensitive(fBackup, "title");
    organisatorius_backup_set_title(backup, organisatorius_copy_string(backup_title->valuestring));
    cJSON *backup_source = cJSON_GetObjectItemCaseSensitive(fBackup, "source");
    organisatorius_backup_set_source(backup, organisatorius_copy_string(backup_source->valuestring));
    cJSON *backup_target = cJSON_GetObjectItemCaseSensitive(fBackup, "target");
    organisatorius_backup_set_target(backup, organisatorius_copy_string(backup_target->valuestring));
    cJSON* zeit = cJSON_GetObjectItemCaseSensitive(fBackup, "last_done");
    organisatorius_backup_set_last_done(backup, g_date_time_new_from_iso8601(zeit->valuestring, NULL));
    cJSON *ordner = cJSON_GetObjectItemCaseSensitive(fBackup, "dir");
    organisatorius_backup_set_dir(backup, ordner->valueint ? TRUE : FALSE);
    cJSON *type = cJSON_GetObjectItemCaseSensitive(fBackup, "type");
    organisatorius_backup_set_backup_type(backup, type->valueint);
    cJSON *mode = cJSON_GetObjectItemCaseSensitive(fBackup, "mode");
    organisatorius_backup_set_mode(backup, mode->valueint);
    g_list_store_append(backup_store, backup);
  }

  cJSON *subscriptions = cJSON_GetObjectItemCaseSensitive(kData, "subscriptions");
  cJSON *fSubscription = NULL;
  cJSON_ArrayForEach(fSubscription, subscriptions) {
    OrganisatoriusSubscription *subscription = organisatorius_subscription_new();
    cJSON *title = cJSON_GetObjectItemCaseSensitive(fSubscription, "title");
    organisatorius_subscription_set_title(subscription, organisatorius_copy_string(title->valuestring));
    cJSON *price = cJSON_GetObjectItemCaseSensitive(fSubscription, "price");
    organisatorius_subscription_set_price(subscription, title->valuedouble);
    cJSON *billing_cycle = cJSON_GetObjectItemCaseSensitive(fSubscription, "billing_cycle");
    organisatorius_subscription_set_billing_cycle(subscription, billing_cycle->valueint);
    g_list_store_append(subscription_store, subscription);
  }

  cJSON_Delete (kData);
}

void save_file(char* file,
                GListStore* kalender_store,
                GListStore* tasks_store,
                GListStore *projects_store,
                GListStore *link_store,
                GListStore *backup_store,
                GListStore *subscription_store) {
  int i;
  FILE * f = fopen (file, "w");
  cJSON * kData = cJSON_CreateObject();
  int kalender_l = g_list_model_get_n_items ( G_LIST_MODEL (kalender_store));
  cJSON * termine = cJSON_CreateArray();
  cJSON_AddItemToObject (kData, "termine", termine);
  for (i = 0; i < kalender_l; i++ ) {
  	cJSON *termin = cJSON_CreateObject();
  	OrganisatoriusTermin* t = ORGANISATORIUS_TERMIN (g_list_model_get_item ( G_LIST_MODEL (kalender_store), i));
  	cJSON_AddItemToObject(termin, "betreff", cJSON_CreateString (organisatorius_termin_get_betreff (t)));
    cJSON_AddItemToObject(termin, "time", cJSON_CreateString(g_date_time_format_iso8601(organisatorius_termin_get_time(t))));
    cJSON_AddItemToObject(termin, "dauer", cJSON_CreateNumber(organisatorius_termin_get_dauer (t)));
    cJSON_AddItemToObject(termin, "info", cJSON_CreateString(organisatorius_termin_get_info(t)));
    gboolean mehrtaegig = organisatorius_termin_get_mehrtaegig(t);
    cJSON_AddItemToObject(termin, "mehrtaegig", cJSON_CreateBool(mehrtaegig));
    if ( mehrtaegig == TRUE ) {
      cJSON_AddItemToObject(termin, "tage", cJSON_CreateNumber(organisatorius_termin_get_tage(t)));
    }
    cJSON_AddItemToObject(termine, "termin", termin);
  }
  cJSON * tasks = cJSON_CreateArray();
  cJSON_AddItemToObject (kData, "tasks", tasks);
  int tasks_l = g_list_model_get_n_items ( G_LIST_MODEL (tasks_store));
  for ( i = 0; i < tasks_l; i++ ) {
    cJSON * task = cJSON_CreateObject();
    OrganisatoriusTask * t = ORGANISATORIUS_TASK (g_list_model_get_item ( G_LIST_MODEL (tasks_store), i));
    cJSON_AddItemToObject(task, "name", cJSON_CreateString (organisatorius_task_get_name (t)));
    cJSON_AddItemToObject(task, "description", cJSON_CreateString (organisatorius_task_get_description (t)));
    cJSON_AddItemToObject(task, "status", cJSON_CreateNumber(organisatorius_task_get_status(t)));
    cJSON_AddItemToObject(tasks, "task", task);
  }
  cJSON *projects = cJSON_CreateArray();
  cJSON_AddItemToObject(kData, "projects", projects);
  int projects_l = g_list_model_get_n_items(G_LIST_MODEL(projects_store));
  for ( i = 0; i < projects_l; i++ ) {
    cJSON *p = cJSON_CreateObject();
    OrganisatoriusProject *project = ORGANISATORIUS_PROJECT(g_list_model_get_item(G_LIST_MODEL(projects_store), i));
    cJSON_AddItemToObject(p, "name", cJSON_CreateString(organisatorius_project_get_name(project)));
    cJSON_AddItemToObject(p, "description", cJSON_CreateString(organisatorius_project_get_description(project)));
    cJSON_AddItemToObject(p, "priority", cJSON_CreateNumber(organisatorius_project_get_priority(project)));
    cJSON_AddItemToObject(p, "scale", cJSON_CreateNumber(organisatorius_project_get_scale(project)));
    cJSON_AddItemToObject(projects, "project", p);
  }
  cJSON *links = cJSON_CreateArray();
  cJSON_AddItemToObject(kData, "links", links);
  int links_l = g_list_model_get_n_items(G_LIST_MODEL(link_store));
  for ( i = 0; i < links_l; i++ ) {
    cJSON *l = cJSON_CreateObject();
    OrganisatoriusLink *link = ORGANISATORIUS_LINK(g_list_model_get_item(G_LIST_MODEL(link_store), i));
    cJSON_AddItemToObject(l, "name", cJSON_CreateString(organisatorius_link_get_name(link)));
    cJSON_AddItemToObject(l, "link", cJSON_CreateString(organisatorius_link_get_link(link)));
    cJSON_AddItemToObject(links, "link", l);
  }
  fputs ( cJSON_Print(kData), f );
  fclose ( f );
  cJSON_Delete(kData);
}