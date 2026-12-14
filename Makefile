# Compiler
CC = clang

# Homebrew installation directory
BREW_PREFIX = $(shell brew --prefix)

# Compiler settings
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g
CPPFLAGS = -Iinclude -I$(BREW_PREFIX)/include

# raylib and macOS libraries
LDFLAGS = -L$(BREW_PREFIX)/lib -lraylib \
          -framework OpenGL \
          -framework Cocoa \
          -framework IOKit \
          -framework CoreVideo

# Project files
TARGET = build/snake
SRC = $(wildcard src/*.c)

# Default command
all: $(TARGET)

# Compile the game
$(TARGET): $(SRC) | build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

# Create build directory
build:
	mkdir -p build

# Run the game
run: $(TARGET)
	./$(TARGET)

# Remove compiled files
clean:
	rm -rf build

.PHONY: all run clean