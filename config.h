#pragma once

typedef struct _Config {
	char * data_file;
} Config;

Config* create_empty_config();

Config* load_config();

void save_config(Config* config);