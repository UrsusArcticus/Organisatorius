CC := gcc
CFLAGS := $(shell pkg-config --cflags gtk4) -O2 -Wall
LDLIBS := $(shell pkg-config --libs gtk4) -lm

TARGET := organisatorius
SOURCES := $(wildcard *.c) cJSON/cJSON.c
RESOURCE_SOURCE := build/resources.c
OBJECTS := $(patsubst %.c,build/%.o,$(SOURCES)) build/resources.o
DEPENDENCIES := $(OBJECTS:.o=.d)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) -o $@ $^ $(LDLIBS)

build/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -MMD -MP -c -o $@ $<

$(RESOURCE_SOURCE): resources.gresource.xml $(wildcard resources/*)
	@mkdir -p $(@D)
	glib-compile-resources --target=$@ --generate-source --sourcedir=resources resources.gresource.xml

build/resources.o: $(RESOURCE_SOURCE)
	$(CC) $(CFLAGS) -MMD -MP -c -o $@ $<

clean:
	rm -rf build $(TARGET)

-include $(DEPENDENCIES)