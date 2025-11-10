CC=gcc
CFLAGS=`pkg-config gtk4 --cflags --libs` -lm

ODIR=build

DEPS = backup.h backup_view.h backup_window.h calendar.h config.h document.h document_view.h file.h kalender_view.h link.h link_view.h link_window.h project.h project_creation.h project_view.h subscription.h subscription_view.h task.h task_creation.h task_view.h termin.h termin_window.h tools.h
_OBJ = backup.o backup_view.o backup_window.o calendar.o config.o document.o document_view.o file.o kalender_view.o link.o link_view.o link_window.o project.o project_creation.o project_view.o subscription.o subscription_view.o task.o task_creation.o task_view.o termin.o termin_window.o tools.o organisatorius.o
OBJ = $(patsubst %,$(ODIR)/%,$(_OBJ))

$(ODIR)/%.o: %.c $(DEPS)
	@mkdir -p $(@D)
	$(CC) -c -o $@ $< $(CFLAGS)

organisatorius: $(OBJ) $(ODIR)/cJSON.o
	$(CC) -o $@ $^ $(CFLAGS)

$(ODIR)/cJSON.o: cJSON/cJSON.c
	@mkdir -p $(@D)
	$(CC) -c -o $@ $^ $(CFLAGS)