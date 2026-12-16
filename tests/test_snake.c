
#include <stdio.h>
#include <assert.h>

#include "snake.h"
#include "config.h"

void test_snake_create(void)
{
    Snake snake = {0};

    assert(snake_create(&snake) == 1);

    assert(snake.length == INITIAL_LENGTH);
    assert(snake.capacity == INITIAL_CAPACITY);
    assert(snake.direction == RIGHT);

    assert(snake.segments[0].position.x == GRID_WIDTH / 2);
    assert(snake.segments[0].position.y == GRID_HEIGHT / 2);

    assert(snake.segments[1].position.x == GRID_WIDTH / 2 - 1);
    assert(snake.segments[2].position.x == GRID_WIDTH / 2 - 2);

    snake_destroy(&snake);

    printf("PASS: Snake creation\n");
}

void test_snake_move(void)
{
    Snake snake = {0};

    assert(snake_create(&snake) == 1);

    snake_move(&snake);

    assert(snake.segments[0].position.x == GRID_WIDTH / 2 + 1);
    assert(snake.segments[0].position.y == GRID_HEIGHT / 2);

    assert(snake.segments[1].position.x == GRID_WIDTH / 2);
    assert(snake.segments[2].position.x == GRID_WIDTH / 2 - 1);

    snake_destroy(&snake);

    printf("PASS: Snake movement\n");
}

void test_snake_direction(void)
{
    Snake snake = {0};

    assert(snake_create(&snake) == 1);

    snake_change_direction(&snake, UP);
    assert(snake.direction == UP);

    snake_change_direction(&snake, DOWN);
    assert(snake.direction == UP);

    snake_change_direction(&snake, LEFT);
    assert(snake.direction == LEFT);

    snake_change_direction(&snake, RIGHT);
    assert(snake.direction == LEFT);

    snake_change_direction(&snake, DOWN);
    assert(snake.direction == DOWN);

    snake_destroy(&snake);

    printf("PASS: Direction changes and reversal prevention\n");
}

void test_snake_grow(void)
{
    Snake snake = {0};

    assert(snake_create(&snake) == 1);

    assert(snake_grow(&snake) == 1);

    assert(snake.length == 4);
    assert(snake.capacity == 4);

    assert(snake_grow(&snake) == 1);

    assert(snake.length == 5);
    assert(snake.capacity == 8);

    snake_destroy(&snake);

    printf("PASS: Snake growth and dynamic allocation\n");
}

void test_wall_collision(void)
{
    Snake snake = {0};

    assert(snake_create(&snake) == 1);

    snake.segments[0].position.x = -1;
    assert(snake_check_wall_collision(&snake) == 1);

    snake.segments[0].position.x = GRID_WIDTH;
    assert(snake_check_wall_collision(&snake) == 1);

    snake.segments[0].position.x = 5;
    snake.segments[0].position.y = -1;
    assert(snake_check_wall_collision(&snake) == 1);

    snake.segments[0].position.y = GRID_HEIGHT;
    assert(snake_check_wall_collision(&snake) == 1);

    snake.segments[0].position.x = 5;
    snake.segments[0].position.y = 5;
    assert(snake_check_wall_collision(&snake) == 0);

    snake_destroy(&snake);

    printf("PASS: Wall collision detection\n");
}

void test_self_collision(void)
{
    Snake snake = {0};

    assert(snake_create(&snake) == 1);

    assert(snake_check_self_collision(&snake) == 0);

    snake.segments[0].position.x =
        snake.segments[1].position.x;

    snake.segments[0].position.y =
        snake.segments[1].position.y;

    assert(snake_check_self_collision(&snake) == 1);

    snake_destroy(&snake);

    printf("PASS: Self collision detection\n");
}

int main(void)
{
    printf("Running snake mechanics tests...\n\n");

    test_snake_create();
    test_snake_move();
    test_snake_direction();
    test_snake_grow();
    test_wall_collision();
    test_self_collision();

    printf("\nAll 6 test groups passed.\n");

    return 0;
}
