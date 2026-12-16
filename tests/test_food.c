
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "food.h"
#include "config.h"

int main(void)
{
    Snake snake = {0};
    Food food = {0};

    int totalCells = GRID_WIDTH * GRID_HEIGHT;

    snake.capacity = totalCells;

    snake.segments = malloc(
        snake.capacity * sizeof(Segment)
    );

    if (snake.segments == NULL)
    {
        printf("Memory allocation failed.\n");
        return 1;
    }

    snake.length = 3;

    snake.segments[0].position = (Position){5, 5};
    snake.segments[1].position = (Position){4, 5};
    snake.segments[2].position = (Position){3, 5};

    // Test 1: Occupied cell
    assert(food_is_on_snake((Position){5, 5}, &snake) == 1);

    printf("PASS: Occupied cell detection\n");

    // Test 2: Empty cell
    assert(food_is_on_snake((Position){0, 0}, &snake) == 0);

    printf("PASS: Empty cell detection\n");

    // Test 3: Normal food generation
    for (int i = 0; i < 100; i++)
    {
        assert(food_generate(&food, &snake) == 1);

        assert(food.active == 1);

        assert(food.position.x >= 0);
        assert(food.position.x < GRID_WIDTH);

        assert(food.position.y >= 0);
        assert(food.position.y < GRID_HEIGHT);

        assert(food_is_on_snake(food.position, &snake) == 0);
    }

    printf("PASS: 100 valid food generations\n");

    // Prepare an almost full board
    snake.length = totalCells - 1;

    for (int i = 0; i < snake.length; i++)
    {
        snake.segments[i].position.x = i % GRID_WIDTH;
        snake.segments[i].position.y = i / GRID_WIDTH;
    }

    // Test 4: Only one empty cell
    assert(food_generate(&food, &snake) == 1);

    assert(food.active == 1);
    assert(food.position.x == GRID_WIDTH - 1);
    assert(food.position.y == GRID_HEIGHT - 1);

    printf("PASS: Almost full board\n");

    // Prepare a completely full board
    snake.segments[totalCells - 1].position = 
        (Position){GRID_WIDTH - 1, GRID_HEIGHT - 1};

    snake.length = totalCells;

    // Test 5: Full board
    assert(food_generate(&food, &snake) == 0);
    assert(food.active == 0);

    printf("PASS: Completely full board\n");

    free(snake.segments);
    snake.segments = NULL;

    printf("\nAll food tests passed!\n");

    return 0;
}
