
#include "food.h"
#include "config.h"
#include "raylib.h"

int food_is_on_snake(Position position, const Snake *snake)
{
    for (int i = 0; i < snake->length; i++)
    {
        if (snake->segments[i].position.x == position.x &&
            snake->segments[i].position.y == position.y)
        {
            return 1;
        }
    }

    return 0;
}

int food_generate(Food *food, const Snake *snake)
{
    int emptyCount = 0;

    for (int y = 0; y < GRID_HEIGHT; y++)
    {
        for (int x = 0; x < GRID_WIDTH; x++)
        {
            Position position = {x, y};

            if (!food_is_on_snake(position, snake))
            {
                emptyCount++;
            }
        }
    }

    if (emptyCount == 0)
    {
        food->active = 0;
        return 0;
    }

    int target = GetRandomValue(0, emptyCount - 1);

    for (int y = 0; y < GRID_HEIGHT; y++)
    {
        for (int x = 0; x < GRID_WIDTH; x++)
        {
            Position position = {x, y};

            if (!food_is_on_snake(position, snake))
            {
                if (target == 0)
                {
                    food->position = position;
                    food->active = 1;
                    return 1;
                }

                target--;
            }
        }
    }

    food->active = 0;
    return 0;
}
