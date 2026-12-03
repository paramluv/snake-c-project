CC = clang

RAYLIB_PATH = $(HOME)/Libraries/raylib/src

CFLAGS = -Wall -Wextra -std=c11 -g \
         -Iinclude -I$(RAYLIB_PATH)

LIBS = -L$(RAYLIB_PATH) -lraylib \
       -framework OpenGL \
       -framework Cocoa \
       -framework IOKit \
       -framework CoreVideo

SRC = $(wildcard src/*.c)

snake: $(SRC) $(wildcard include/*.h)
	$(CC) $(CFLAGS) $(SRC) -o snake $(LIBS)

run: snake
	./snake

clean:
	rm -f snake

.PHONY: run clean