
Compile
-------
gcc $(pkg-config gtk4 --cflags --libs) tools.c termin.c -lm task.c project.c termin_window.c file.c config.c kalender_view.c task_view.c project_view.c project_creation.c task_creation.c backup.c document.c document_view.c backup_view.c backup_window.c link.c link_view.c link_window.c subscription.c subscription_view.c calendar.c organisatorius.c cJSON/cJSON.c -o organisatorius

