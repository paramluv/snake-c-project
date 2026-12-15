
#ifndef FOOD_H
#define FOOD_H

#include "types.h"

int food_generate(Food *food, const Snake *snake);

int food_is_on_snake(Position position, const Snake *snake);

#endif
