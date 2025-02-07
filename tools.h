#pragma once

#include <gtk/gtk.h>

char* kalendarius_copy_string (const char* source);
char* kalendarius_concat_strings (const char* s1, const char* s2);
int kalendarius_calc_digits(int value);
GDate* kalendarius_get_date_today();
