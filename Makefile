CC = clang

BREW_PREFIX := $(shell brew --prefix 2>/dev/null)

ifneq ($(wildcard $(HOME)/Libraries/raylib/src/libraylib.a),)
    RAYLIB_INCLUDE = $(HOME)/Libraries/raylib/src
    RAYLIB_LIB = $(HOME)/Libraries/raylib/src
else
    RAYLIB_INCLUDE = $(BREW_PREFIX)/include
    RAYLIB_LIB = $(BREW_PREFIX)/lib
endif

CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g

CPPFLAGS = -Iinclude -I$(RAYLIB_INCLUDE)

LDFLAGS = -L$(RAYLIB_LIB) -lraylib \
          -framework OpenGL \
          -framework Cocoa \
          -framework IOKit \
          -framework CoreVideo

TARGET = build/snake
SRC = $(wildcard src/*.c)
HEADERS = $(wildcard include/*.h)

all: $(TARGET)

$(TARGET): $(SRC) $(HEADERS) | build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

build:
	mkdir -p build

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build

.PHONY: all run clean
