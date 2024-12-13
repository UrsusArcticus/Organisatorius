#include "tools.h"
#include <gtk/gtk.h>
#include <string.h>

char* copy_string (const char* source) {
  char* new_string = malloc (strlen (source) + 1);
  strcpy (new_string, source);
  return new_string;
}

char* concat_strings (const char* s1, const char* s2) {
  char* s = malloc(strlen(s1) + strlen(s2) + 1);
  strcpy(s, ""); // NULL - Terminierung hinzufügen
  strcat(s, s1);
  strcat(s, s2);
  return s;
}

int calc_digits(int value) {
  if (value > 99) {
    return 3;
  }
  if (value > 9) {
    return 2;
  }
  return 1;
}