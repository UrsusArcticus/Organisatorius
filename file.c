#include "file.h"
#include "termin.h"
#include "task.h"
#include "tools.h"
#include "cJSON/cJSON.h"

void load_file (char* file, GListStore* kalender_store, GListStore* tasks_store) {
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
    kalendarius_termin_set_betreff(termin, copy_string(betreff->valuestring));
    cJSON* zeit = cJSON_GetObjectItemCaseSensitive(t, "time");
    kalendarius_termin_set_time(termin, g_date_time_new_from_iso8601(zeit->valuestring, NULL));
    cJSON* dauer = cJSON_GetObjectItemCaseSensitive(t, "dauer");
    kalendarius_termin_set_dauer(termin, dauer->valueint);
    cJSON* info = cJSON_GetObjectItemCaseSensitive(t, "info");
    kalendarius_termin_set_info(termin, copy_string(info->valuestring));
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
    kalendarius_task_set_name(task, copy_string(task_name->valuestring));
    cJSON* task_description = cJSON_GetObjectItemCaseSensitive (ftask, "description");
    kalendarius_task_set_description(task, copy_string(task_description->valuestring));
    cJSON* task_status = cJSON_GetObjectItemCaseSensitive (ftask, "status");
    kalendarius_task_set_status (task, task_status->valueint);
    g_list_store_append (tasks_store, task);
  }
  cJSON_Delete (kData);
}

void save_file(char* file, GListStore* kalender_store, GListStore* tasks_store) {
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
    cJSON_AddItemToObject (tasks, "task", task);
  }
  fputs ( cJSON_Print(kData), f );
  fclose ( f );
  cJSON_Delete(kData);
}