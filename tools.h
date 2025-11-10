#pragma once

#include <gtk/gtk.h>

char* organisatorius_copy_string (const char* source);
char* organisatorius_concat_strings (const char* s1, const char* s2);
int organisatorius_calc_digits(int value);
GDate* organisatorius_get_date_today();
char* organisatorius_copy_first_line(const char*);