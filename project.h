#pragma once

#include <gtk/gtk.h>
#include <time.h>

G_BEGIN_DECLS

/* Type declaration */

#define KALENDARIUS_TYPE_PROJECT kalendarius_project_get_type()
G_DECLARE_FINAL_TYPE (KalendariusProject, kalendarius_projects, KALENDARIUS, PROJECT, GObject)

KalendariusProject* kalendarius_project_new(void);

G_END_DECLS