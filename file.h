#pragma once

#include <gtk/gtk.h>

void load_file(char* file, GListStore* kalender_store, GListStore* tasks_store);

void save_file(char* file, GListStore* kalender_store, GListStore* tasks_store);