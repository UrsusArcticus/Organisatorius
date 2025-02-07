#include "file.h"
#include "termin.h"
#include "task.h"
#include "project.h"
#include "tools.h"
#include "cJSON/cJSON.h"

void load_file (char* file, GListStore* kalender_store, GListStore* tasks_store, GListStore *projects_store) {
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
    KalendariusTermin * termin = kalendarius_termin_new();
    cJSON* betreff = cJSON_GetObjectItemCaseSensitive(t, "betreff");
    kalendarius_termin_set_betreff(termin, kalendarius_copy_string(betreff->valuestring));
    cJSON* zeit = cJSON_GetObjectItemCaseSensitive(t, "time");
    kalendarius_termin_set_time(termin, g_date_time_new_from_iso8601(zeit->valuestring, NULL));
    cJSON* dauer = cJSON_GetObjectItemCaseSensitive(t, "dauer");
    kalendarius_termin_set_dauer(termin, dauer->valueint);
    cJSON* info = cJSON_GetObjectItemCaseSensitive(t, "info");
    kalendarius_termin_set_info(termin, kalendarius_copy_string(info->valuestring));
    cJSON* mehrtaegig = cJSON_GetObjectItemCaseSensitive(t, "mehrtaegig");
    kalendarius_termin_set_mehrtaegig(termin, mehrtaegig->valueint ? TRUE : FALSE);
    if ( mehrtaegig->valueint > 0 ) {
      cJSON* tage = cJSON_GetObjectItemCaseSensitive(t, "tage");
      kalendarius_termin_set_tage(termin, tage->valueint);
    }
    g_list_store_append (kalender_store, termin);
  }
  cJSON *tasks = cJSON_GetObjectItemCaseSensitive (kData, "tasks");
  cJSON *ftask = NULL;
  cJSON_ArrayForEach(ftask, tasks) {
    KalendariusTask* task = kalendarius_task_new();
    cJSON* task_name = cJSON_GetObjectItemCaseSensitive (ftask, "name");
    kalendarius_task_set_name(task, kalendarius_copy_string(task_name->valuestring));
    cJSON* task_description = cJSON_GetObjectItemCaseSensitive (ftask, "description");
    kalendarius_task_set_description(task, kalendarius_copy_string(task_description->valuestring));
    cJSON* task_status = cJSON_GetObjectItemCaseSensitive (ftask, "status");
    kalendarius_task_set_status (task, task_status->valueint);
    g_list_store_append (tasks_store, task);
  }

  cJSON *projects = cJSON_GetObjectItemCaseSensitive(kData, "projects");
  cJSON *fProject = NULL;
  cJSON_ArrayForEach(fProject, projects) {
    KalendariusProject *project = kalendarius_project_new();
    cJSON *project_name = cJSON_GetObjectItemCaseSensitive(fProject, "name");
    kalendarius_project_set_name(project, kalendarius_copy_string(project_name->valuestring));
    cJSON *project_description = cJSON_GetObjectItemCaseSensitive(fProject, "description");
    kalendarius_project_set_description(project, kalendarius_copy_string(project_description->valuestring));
    cJSON *project_priority = cJSON_GetObjectItemCaseSensitive(fProject, "priority");
    kalendarius_project_set_priority(project, project_priority->valueint);
    cJSON *project_scale = cJSON_GetObjectItemCaseSensitive(fProject, "scale");
    kalendarius_project_set_scale(project, project_scale->valueint);
    g_list_store_append(projects_store, project);
  }

  cJSON_Delete (kData);
}

void save_file(char* file, GListStore* kalender_store, GListStore* tasks_store, GListStore *projects_store) {
  int i;
  FILE * f = fopen (file, "w");
  cJSON * kData = cJSON_CreateObject();
  int kalender_l = g_list_model_get_n_items ( G_LIST_MODEL (kalender_store));
  cJSON * termine = cJSON_CreateArray();
  cJSON_AddItemToObject (kData, "termine", termine);
  for (i = 0; i < kalender_l; i++ ) {
  	cJSON *termin = cJSON_CreateObject();
  	KalendariusTermin* t = KALENDARIUS_TERMIN (g_list_model_get_item ( G_LIST_MODEL (kalender_store), i));
  	cJSON_AddItemToObject(termin, "betreff", cJSON_CreateString (kalendarius_termin_get_betreff (t)));
    cJSON_AddItemToObject(termin, "time", cJSON_CreateString(g_date_time_format_iso8601(kalendarius_termin_get_time(t))));
    cJSON_AddItemToObject(termin, "dauer", cJSON_CreateNumber(kalendarius_termin_get_dauer (t)));
    cJSON_AddItemToObject(termin, "info", cJSON_CreateString(kalendarius_termin_get_info(t)));
    gboolean mehrtaegig = kalendarius_termin_get_mehrtaegig(t);
    cJSON_AddItemToObject(termin, "mehrtaegig", cJSON_CreateBool(mehrtaegig));
    if ( mehrtaegig == TRUE ) {
      cJSON_AddItemToObject(termin, "tage", cJSON_CreateNumber(kalendarius_termin_get_tage(t)));
    }
    cJSON_AddItemToObject(termine, "termin", termin);
  }
  cJSON * tasks = cJSON_CreateArray();
  cJSON_AddItemToObject (kData, "tasks", tasks);
  int tasks_l = g_list_model_get_n_items ( G_LIST_MODEL (tasks_store));
  for ( i = 0; i < tasks_l; i++ ) {
    cJSON * task = cJSON_CreateObject();
    KalendariusTask * t = KALENDARIUS_TASK (g_list_model_get_item ( G_LIST_MODEL (tasks_store), i));
    cJSON_AddItemToObject(task, "name", cJSON_CreateString (kalendarius_task_get_name (t)));
    cJSON_AddItemToObject(task, "description", cJSON_CreateString (kalendarius_task_get_description (t)));
    cJSON_AddItemToObject(task, "status", cJSON_CreateNumber(kalendarius_task_get_status(t)));
    cJSON_AddItemToObject(tasks, "task", task);
  }
  cJSON *projects = cJSON_CreateArray();
  cJSON_AddItemToObject(kData, "projects", projects);
  int projects_l = g_list_model_get_n_items(G_LIST_MODEL(projects_store));
  for ( i = 0; i < projects_l; i++ ) {
    cJSON *p = cJSON_CreateObject();
    KalendariusProject *project = KALENDARIUS_PROJECT(g_list_model_get_item(G_LIST_MODEL(projects_store), i));
    cJSON_AddItemToObject(p, "name", cJSON_CreateString(kalendarius_project_get_name(project)));
    cJSON_AddItemToObject(p, "description", cJSON_CreateString(kalendarius_project_get_description(project)));
    cJSON_AddItemToObject(p, "priority", cJSON_CreateNumber(kalendarius_project_get_priority(project)));
    cJSON_AddItemToObject(p, "scale", cJSON_CreateNumber(kalendarius_project_get_scale(project)));
    cJSON_AddItemToObject(projects, "project", p);
  }
  fputs ( cJSON_Print(kData), f );
  fclose ( f );
  cJSON_Delete(kData);
}