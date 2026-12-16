
#include <stdlib.h>

#include "snake.h"
#include "config.h"

int snake_create(Snake *snake)
{
    if (snake == NULL)
    {
        return 0;
    }

    snake->segments = malloc(INITIAL_CAPACITY * sizeof(Segment));

    if (snake->segments == NULL)
    {
        snake->length = 0;
        snake->capacity = 0;
        return 0;
    }

    snake->length = INITIAL_LENGTH;
    snake->capacity = INITIAL_CAPACITY;
    snake->direction = RIGHT;

    int startX = GRID_WIDTH / 2;
    int startY = GRID_HEIGHT / 2;

    for (int i = 0; i < INITIAL_LENGTH; i++)
    {
        snake->segments[i].position.x = startX - i;
        snake->segments[i].position.y = startY;
    }

    return 1;
}

void snake_destroy(Snake *snake)
{
    if (snake == NULL)
    {
        return;
    }

    free(snake->segments);

    snake->segments = NULL;
    snake->length = 0;
    snake->capacity = 0;
}

void snake_move(Snake *snake)
{
    if (snake == NULL || snake->segments == NULL ||
        snake->length <= 0)
    {
        return;
    }

    for (int i = snake->length - 1; i > 0; i--)
    {
        snake->segments[i] = snake->segments[i - 1];
    }

    switch (snake->direction)
    {
        case UP:
            snake->segments[0].position.y--;
            break;

        case DOWN:
            snake->segments[0].position.y++;
            break;

        case LEFT:
            snake->segments[0].position.x--;
            break;

        case RIGHT:
            snake->segments[0].position.x++;
            break;
    }
}

void snake_change_direction(Snake *snake, Direction newDirection)
{
    if (snake == NULL || snake->segments == NULL)
    {
        return;
    }

    Direction current = snake->direction;

    if (newDirection < UP || newDirection > RIGHT)
    {
        return;
    }

    if ((current == UP && newDirection == DOWN) ||
        (current == DOWN && newDirection == UP) ||
        (current == LEFT && newDirection == RIGHT) ||
        (current == RIGHT && newDirection == LEFT))
    {
        return;
    }

    snake->direction = newDirection;
}

int snake_grow(Snake *snake)
{
    if (snake == NULL || snake->segments == NULL ||
        snake->length <= 0)
    {
        return 0;
    }

    if (snake->length == snake->capacity)
    {
        int newCapacity = snake->capacity * 2;

        Segment *newSegments = realloc(
            snake->segments,
            newCapacity * sizeof(Segment)
        );

        if (newSegments == NULL)
        {
            return 0;
        }

        snake->segments = newSegments;
        snake->capacity = newCapacity;
    }

    snake->segments[snake->length] =
        snake->segments[snake->length - 1];

    snake->length++;

    return 1;
}

int snake_check_wall_collision(const Snake *snake)
{
    if (snake == NULL || snake->segments == NULL ||
        snake->length <= 0)
    {
        return 0;
    }

    Position head = snake->segments[0].position;

    return (
        head.x < 0 ||
        head.x >= GRID_WIDTH ||
        head.y < 0 ||
        head.y >= GRID_HEIGHT
    );
}

int snake_check_self_collision(const Snake *snake)
{
    if (snake == NULL || snake->segments == NULL ||
        snake->length <= 1)
    {
        return 0;
    }

    Position head = snake->segments[0].position;

    for (int i = 1; i < snake->length; i++)
    {
        if (head.x == snake->segments[i].position.x &&
            head.y == snake->segments[i].position.y)
        {
            return 1;
        }
    }

    return 0;
}
