CC := gcc
PKG_CONFIG := pkg-config

SDL3_CFLAGS := $(shell $(PKG_CONFIG) --cflags sdl3 2>/dev/null)
SDL3_LIBS   := $(shell $(PKG_CONFIG) --libs sdl3 2>/dev/null || echo -lSDL3)

CPPFLAGS := -I.
CFLAGS   := -O2
LDFLAGS  :=
LDLIBS   :=

SOURCES := main.c dialogs.c saveload.c visual.c tile.c
OBJECTS := $(SOURCES:.c=.o)
DEPS    := $(OBJECTS:.o=.d)

TARGET := lvleditor

.PHONY: all debug clean run

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(LDFLAGS) -o $@ $^ $(SDL3_LIBS) $(LDLIBS)

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SDL3_CFLAGS) -MMD -MP -c $< -o $@

debug:
	$(MAKE) clean
	$(MAKE) CFLAGS="-O0 -g -Wall -Wextra" $(TARGET)

clean:
	$(RM) $(OBJECTS) $(DEPS) $(TARGET) a.out

run: $(TARGET)
	./$(TARGET)

-include $(DEPS)
