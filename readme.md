
Compile
-------
gcc $(pkg-config gtk4 --cflags --libs) tools.c termin.c task.c recurrent_task.c project.c termin_window.c kalendarius.c cJSON/cJSON.c -o kalendarius

