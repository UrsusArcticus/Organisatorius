#include "tools.h"
#include <gtk/gtk.h>

char* copy_string (const char* source) {
  char* new_string = malloc (strlen (source) + 1);
  strcpy (new_string, source);
  return new_string;
}
