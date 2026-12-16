#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>

#include "game.h"
#include "snake.h"
#include "config.h"
#include "menu.h"

// Advance the game by one movement interval.
static void step(GameState *game)
{
    game_update(game, game->moveInterval);
}

// Test 1: Game creation
void test_game_creation(void)
{
    GameState *game = game_create();

    assert(game != NULL);
    assert(game->status == MENU);

    game_destroy(game);

    printf("PASS: Game creation\n");
}

// Test 2: Starting difficulty
void test_difficulty(void)
{
    GameState *game = game_create();
    assert(game != NULL);

    assert(game_start(game, MENU_NORMAL));
    assert(game->status == PLAYING);
    assert(fabsf(game->moveInterval -
                 NORMAL_INTERVAL) < 0.0001f);

    assert(game_start(game, MENU_HARD));
    assert(fabsf(game->moveInterval -
                 HARD_INTERVAL) < 0.0001f);

    game_destroy(game);

    printf("PASS: Difficulty selection\n");
}

// Test 3: Automatic movement
void test_movement(void)
{
    GameState *game = game_create();
    assert(game != NULL);
    assert(game_start(game, MENU_NORMAL));

    game->food.active = 0;

    int oldX = game->snake.segments[0].position.x;

    game_update(game, 0.05f);

    assert(game->snake.segments[0].position.x == oldX);

    game_update(game, 0.16f);

    assert(game->snake.segments[0].position.x == oldX + 1);

    game_destroy(game);

    printf("PASS: Automatic timed movement\n");
}

// Test 4: Food consumption and growth
void test_food_consumption(void)
{
    GameState *game = game_create();
    assert(game != NULL);
    assert(game_start(game, MENU_NORMAL));

    Position head = game->snake.segments[0].position;

    game->food.position = (Position){head.x + 1, head.y};
    game->food.active = 1;

    Position oldTail =
        game->snake.segments[game->snake.length - 1].position;

    int oldLength = game->snake.length;

    step(game);

    assert(game->score == 1);
    assert(game->snake.length == oldLength + 1);

    Position newTail =
        game->snake.segments[game->snake.length - 1].position;

    assert(newTail.x == oldTail.x);
    assert(newTail.y == oldTail.y);

    game_destroy(game);

    printf("PASS: Food consumption, scoring and growth\n");
}

// Test 5: Wall collision
void test_wall_collision(void)
{
    GameState *game = game_create();
    assert(game != NULL);
    assert(game_start(game, MENU_NORMAL));

    game->food.active = 0;

    game->snake.segments[0].position.x = GRID_WIDTH - 1;

    step(game);

    assert(game->status == GAME_OVER);

    game_destroy(game);

    printf("PASS: Wall collision and game over\n");
}

// Test 6: Self collision
void test_self_collision(void)
{
    GameState *game = game_create();
    assert(game != NULL);
    assert(game_start(game, MENU_NORMAL));

    assert(snake_grow(&game->snake));
    assert(snake_grow(&game->snake));

    game->snake.segments[0].position = (Position){5, 5};
    game->snake.segments[1].position = (Position){5, 6};
    game->snake.segments[2].position = (Position){6, 6};
    game->snake.segments[3].position = (Position){6, 5};
    game->snake.segments[4].position = (Position){7, 5};

    game->snake.direction = UP;
    game->pendingDirection = RIGHT;
    game->food.active = 0;

    step(game);

    assert(game->status == GAME_OVER);

    game_destroy(game);

    printf("PASS: Self collision and game over\n");
}

// Test 7: Moving into a vacating tail cell
void test_vacating_tail(void)
{
    GameState *game = game_create();
    assert(game != NULL);
    assert(game_start(game, MENU_NORMAL));

    assert(snake_grow(&game->snake));

    game->snake.segments[0].position = (Position){5, 5};
    game->snake.segments[1].position = (Position){5, 6};
    game->snake.segments[2].position = (Position){6, 6};
    game->snake.segments[3].position = (Position){6, 5};

    game->snake.direction = UP;
    game->pendingDirection = RIGHT;
    game->food.active = 0;

    step(game);

    assert(game->status == PLAYING);
    assert(game->snake.segments[0].position.x == 6);
    assert(game->snake.segments[0].position.y == 5);

    game_destroy(game);

    printf("PASS: Vacating tail exception\n");
}

// Test 8: Pause and resume
void test_pause(void)
{
    GameState *game = game_create();
    assert(game != NULL);
    assert(game_start(game, MENU_NORMAL));

    game->food.active = 0;

    Position oldHead = game->snake.segments[0].position;

    game->status = PAUSED;

    game_update(game, 2.0f);

    assert(game->snake.segments[0].position.x == oldHead.x);
    assert(game->snake.segments[0].position.y == oldHead.y);

    game->status = PLAYING;

    step(game);

    assert(game->snake.segments[0].position.x == oldHead.x + 1);

    game_destroy(game);

    printf("PASS: Pause and resume\n");
}

// Test 9: Speed progression
void test_speed_progression(void)
{
    GameState *game = game_create();
    assert(game != NULL);
    assert(game_start(game, MENU_NORMAL));

    game->score = FOODS_PER_LEVEL - 1;

    Position head = game->snake.segments[0].position;

    game->food.position = (Position){head.x + 1, head.y};
    game->food.active = 1;

    step(game);

    assert(game->score == FOODS_PER_LEVEL);

    assert(fabsf(game->moveInterval -
                 (NORMAL_INTERVAL - SPEED_INCREMENT))
                 < 0.0001f);

    game_destroy(game);

    printf("PASS: Integrated speed progression\n");
}

// Test 10: Full-board victory
void test_victory(void)
{
    GameState *game = game_create();
    assert(game != NULL);
    assert(game_start(game, MENU_NORMAL));

    int totalCells = GRID_WIDTH * GRID_HEIGHT;

    while (game->snake.length < totalCells - 1)
    {
        assert(snake_grow(&game->snake));
    }

    int index = 0;

    // Fill the board in reverse serpentine order,
    // leaving (0, 0) available for the final food.
    for (int y = 0; y < GRID_HEIGHT; y++)
    {
        for (int i = 0; i < GRID_WIDTH; i++)
        {
            int x;

            if (y % 2 == 0)
                x = i;
            else
                x = GRID_WIDTH - 1 - i;

            if (x == 0 && y == 0)
                continue;

            game->snake.segments[index].position =
                (Position){x, y};

            index++;
        }
    }

    game->snake.direction = LEFT;
    game->pendingDirection = LEFT;

    game->food.position = (Position){0, 0};
    game->food.active = 1;

    step(game);

    assert(game->snake.length == totalCells);
    assert(game->status == WON);
    assert(game->food.active == 0);

    game_destroy(game);

    printf("PASS: Full-board victory\n");
}

// Test 11: Repeated restarts
void test_restarts(void)
{
    GameState *game = game_create();
    assert(game != NULL);

    for (int i = 0; i < 100; i++)
    {
        assert(game_start(game, MENU_NORMAL));

        assert(game->snake.length == INITIAL_LENGTH);
        assert(game->snake.capacity == INITIAL_CAPACITY);
        assert(game->score == 0);
        assert(game->status == PLAYING);

        assert(snake_grow(&game->snake));
        assert(snake_grow(&game->snake));

        assert(game->snake.capacity == 8);

        game->score = 10;
        game->status = GAME_OVER;
    }

    game_destroy(game);

    printf("PASS: 100 repeated restarts\n");
}

// Test 12: Multiple movement steps in one frame
void test_slow_frame(void)
{
    GameState *game = game_create();
    assert(game != NULL);
    assert(game_start(game, MENU_NORMAL));

    game->food.active = 0;

    int oldX = game->snake.segments[0].position.x;

    game_update(game, 0.65f);

    assert(game->snake.segments[0].position.x == oldX + 3);

    game_destroy(game);

    printf("PASS: Multiple movement steps per frame\n");
}

int main(void)
{
    printf("Running game integration tests...\n\n");

    test_game_creation();
    test_difficulty();
    test_movement();
    test_food_consumption();
    test_wall_collision();
    test_self_collision();
    test_vacating_tail();
    test_pause();
    test_speed_progression();
    test_victory();
    test_restarts();
    test_slow_frame();

    printf("\nAll 12 integration tests passed!\n");

    return 0;
}
