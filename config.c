#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include "config.h"
#include "tools.h"
#include "cJSON/cJSON.h"

#if defined(__APPLE__)
const char * CONFIG_FILE = "kalendarius.json";
#else
const char * CONFIG_FILE = "config.json";
#endif

char* get_config_dir();

#if defined(__linux__)
char* get_config_dir() {
	return kalendarius_concat_strings (getenv("HOME"), "/.config/kalendarius/");
}
#elif defined(__APPLE__)
char* get_config_dir() {
	return kalendarius_concat_strings (getenv("HOME"), "/Library/Preferences/");
}
#elif defined(_WIN32) || defined(_WIN64)
char* get_config_dir() {
	return kalendarius_concat_strings (getenv("USERPROFILE"), "\\AppData\\Roaming\\kalendarius\\");
}
#endif

void check_config_dir() {
	char *config_dir = get_config_dir();
	struct stat config_dir_stat;
	stat(config_dir, &config_dir_stat);
	if ( S_ISDIR(config_dir_stat.st_mode) == 0 ) {
		mkdir(config_dir, S_IRWXU);
	}
	free(config_dir);
}

Config* create_empty_config() {
	Config* config = malloc(sizeof(Config));
	config->data_file = "";
}

Config* load_config() {
	check_config_dir();
	char *config_dir = get_config_dir();
	char *config_file = kalendarius_concat_strings (config_dir, CONFIG_FILE);
	free(config_dir);
	FILE *f;
	if ( (f = fopen(config_file, "r")) != NULL ) {
		fseek (f, 0, SEEK_END);
  		long size = ftell (f);
  		fseek (f, 0, SEEK_SET);
  		char file_content [size];
  		fread (file_content, 1, size, f);
  		fclose (f);

  		cJSON *configData = cJSON_Parse(file_content);
  		if (configData == NULL) {
  			cJSON_Delete(configData);
  			return NULL;
  		}

		Config* config = create_empty_config();
		cJSON *dataFile = cJSON_GetObjectItemCaseSensitive(configData, "data_file");
		if (dataFile != NULL) {
			config->data_file = kalendarius_copy_string(dataFile->valuestring);
		}
		cJSON_Delete(configData);
		free(config_file);
		return config;
	}
	free(config_file);
	return NULL;
}

void save_config(Config* config) {
	if (config == NULL) {
		return;
	}
	char *config_dir = get_config_dir();
	char *config_file = kalendarius_concat_strings (config_dir, CONFIG_FILE);
	check_config_dir();
	FILE *f;
	if ((f = fopen(config_file, "w")) != NULL) {
		cJSON * configData = cJSON_CreateObject();
		cJSON_AddItemToObject(configData, "data_file", cJSON_CreateString(config->data_file));
		fputs ( cJSON_Print(configData), f );
  		fclose ( f );
  		cJSON_Delete(configData);
	}
	free(config_dir);
	free(config_file);
}