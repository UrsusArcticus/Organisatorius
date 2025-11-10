#include "tools.h"
#include <string.h>

char* organisatorius_copy_string (const char* source) {
  char* new_string = malloc (strlen (source) + 1);
  strcpy (new_string, source);
  return new_string;
}

char* organisatorius_concat_strings (const char* s1, const char* s2) {
  char* s = malloc(strlen(s1) + strlen(s2) + 1);
  strcpy(s, ""); // NULL - Terminierung hinzufügen
  strcat(s, s1);
  strcat(s, s2);
  return s;
}

int organisatorius_calc_digits(int value) {
  if (value > 99) {
    return 3;
  }
  if (value > 9) {
    return 2;
  }
  return 1;
}

GDate* organisatorius_get_date_today() {
  GDateTime *t = g_date_time_new_now_local();
  gint y = g_date_time_get_year(t);
  gint m = g_date_time_get_month(t);
  gint d = g_date_time_get_day_of_month(t);
  GDate *date = g_date_new();
  g_date_set_day(date, d);
  g_date_set_month(date, m);
  g_date_set_year(date, y);
  g_date_time_unref(t);
  return date;
}

char* organisatorius_copy_first_line(const char* s) {
  int l = strlen(s);
  int index = l - 1;
  for (int i = 0; i < l; i++) {
    if (s[i] == '\n') {
      index = i;
      break;
    }
  }
  char* ns = (char*)malloc(index + 1);
  strncpy(ns, (char*)s, index);
  ns[index] = '\0';
  return ns;
}