
Compile
-------
gcc $(pkg-config gtk4 --cflags --libs) tools.c termin.c task.c recurrent_task.c project.c termin_window.c file.c config.c kalender_view.c task_view.c project_view.c project_creation.c task_creation.c calendar.c kalendarius.c cJSON/cJSON.c -o kalendarius

