CC = clang

BREW_PREFIX = $(shell brew --prefix)

CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g
CPPFLAGS = -Iinclude -I$(BREW_PREFIX)/include

LDFLAGS = -L$(BREW_PREFIX)/lib -lraylib \
          -framework OpenGL \
          -framework Cocoa \
          -framework IOKit \
          -framework CoreVideo

TARGET = build/snake
SRC = $(wildcard src/*.c)

all: $(TARGET)

$(TARGET): $(SRC) | build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

build:
	mkdir -p build

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build

.PHONY: all run clean