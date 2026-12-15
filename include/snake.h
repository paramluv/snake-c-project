#ifndef SNAKE_H
#define SNAKE_H

#include "types.h"

int snake_create(Snake *snake);

void snake_destroy(Snake *snake);

void snake_move(Snake *snake);

void snake_change_direction(Snake *snake, Direction newDirection);

int snake_grow(Snake *snake);

int snake_check_wall_collision(const Snake *snake);

int snake_check_self_collision(const Snake *snake);

#endif
