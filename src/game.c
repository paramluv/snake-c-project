#include <stdlib.h>
#include <stdio.h>

#include "raylib.h"
#include "game.h"
#include "snake.h"
#include "score.h"
#include "menu.h"
#include "food.h"
#include "timing.h"
#include "config.h"
#include "ui.h"

// Allocate and initialize the game state.
GameState *game_create(void)
{
    GameState *game = calloc(1, sizeof(GameState));

    if (game == NULL)
    {
        return NULL;
    }

    game->status = MENU;
    game->highScore = score_load();
    game->difficulty = MENU_NORMAL;

    return game;
}

// Release all dynamically allocated memory.
void game_destroy(GameState *game)
{
    if (game == NULL)
    {
        return;
    }

    if (game->snake.segments != NULL)
    {
        snake_destroy(&game->snake);
    }

    free(game);
}

// Start or restart the game.
int game_start(GameState *game, int difficulty)
{
    if (game->snake.segments != NULL)
    {
        snake_destroy(&game->snake);
    }

    game->snake = (Snake){0};
    game->food = (Food){0};
    game->score = 0;

    if (!snake_create(&game->snake))
    {
        fprintf(stderr, "Failed to create snake.\n");

        game->status = MENU;
        return 0;
    }

    game->pendingDirection = game->snake.direction;

    timing_init(game, difficulty);

    if (!food_generate(&game->food, &game->snake))
    {
        game->status = WON;
        return 1;
    }

    game->status = PLAYING;

    return 1;
}

// Prevent the snake from reversing its direction.
static void game_request_direction(GameState *game,
                                   Direction direction)
{
    Direction current = game->snake.direction;

    if ((current == UP && direction == DOWN) ||
        (current == DOWN && direction == UP) ||
        (current == LEFT && direction == RIGHT) ||
        (current == RIGHT && direction == LEFT))
    {
        return;
    }

    game->pendingDirection = direction;
}

// Process keyboard input.
void game_input(GameState *game)
{
    switch (game->status)
    {
        case MENU:
        {
            MenuSelection selection = menu_input();

            if (selection != MENU_NONE)
            {
                game_start(game, selection);
            }

            break;
        }

        case PLAYING:
        {
            if (IsKeyPressed(KEY_P))
            {
                game->status = PAUSED;
                break;
            }

            if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W))
            {
                game_request_direction(game, UP);
            }
            else if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))
            {
                game_request_direction(game, DOWN);
            }
            else if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A))
            {
                game_request_direction(game, LEFT);
            }
            else if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D))
            {
                game_request_direction(game, RIGHT);
            }

            break;
        }

        case PAUSED:
        {
            if (IsKeyPressed(KEY_P))
            {
                game->status = PLAYING;
            }

            break;
        }

        case GAME_OVER:
        case WON:
        {
            if (IsKeyPressed(KEY_R))
            {
                game_start(game, game->difficulty);
            }
            else if (IsKeyPressed(KEY_M))
            {
                game->status = MENU;
            }

            break;
        }
    }
}

// Compare two positions on the board.
static int positions_equal(Position first, Position second)
{
    return first.x == second.x &&
           first.y == second.y;
}

// Update and save the high score.
static void game_update_high_score(GameState *game)
{
    if (game->score > game->highScore)
    {
        game->highScore = game->score;

        if (!score_save(game->highScore))
        {
            fprintf(stderr, "Failed to save high score.\n");
        }
    }
}

// Perform one movement step.
static void game_step(GameState *game)
{
    // Apply the requested direction.
    snake_change_direction(
        &game->snake,
        game->pendingDirection
    );

    game->pendingDirection = game->snake.direction;

    // Remember the tail position before movement.
    Position oldTail =
        game->snake.segments[game->snake.length - 1].position;

    // Move the snake.
    snake_move(&game->snake);

    // Check collision with the walls.
    if (snake_check_wall_collision(&game->snake))
    {
        game->status = GAME_OVER;
        return;
    }

    // Check collision with the snake's body.
    if (snake_check_self_collision(&game->snake))
    {
        game->status = GAME_OVER;
        return;
    }

    Position head = game->snake.segments[0].position;

    // Check whether the snake has reached the food.
    if (game->food.active &&
        positions_equal(head, game->food.position))
    {
        // Increase the snake's length.
        if (!snake_grow(&game->snake))
        {
            fprintf(stderr, "Failed to grow snake.\n");

            game->status = GAME_OVER;
            return;
        }

        // Keep the previous tail position when growing.
        game->snake.segments[
            game->snake.length - 1
        ].position = oldTail;

        // Increase the score.
        game->score++;

        // Update the persistent high score.
        game_update_high_score(game);

        // Increase movement speed when necessary.
        timing_update_speed(game);

        // Generate new food or declare victory.
        if (!food_generate(&game->food, &game->snake))
        {
            game->status = WON;
        }
    }
}

// Update gameplay according to elapsed time.
void game_update(GameState *game, float deltaTime)
{
    if (game->status != PLAYING)
    {
        return;
    }

    // Perform all movement steps that are due.
    while (timing_update(game, deltaTime))
    {
        game_step(game);

        if (game->status != PLAYING)
        {
            break;
        }

        // Do not add the same frame time twice.
        deltaTime = 0.0f;
    }
}

// Draw the snake.
static void game_draw_snake(const Snake *snake)
{
    for (int i = 0; i < snake->length; i++)
    {
        Position position = snake->segments[i].position;

        Color color = GREEN;

        if (i == 0)
        {
            color = DARKGREEN;
        }

        DrawRectangle(
            position.x * CELL_SIZE + 1,
            position.y * CELL_SIZE + HUD_HEIGHT + 1,
            CELL_SIZE - 2,
            CELL_SIZE - 2,
            color
        );
    }
}

// Draw the food.
static void game_draw_food(const Food *food)
{
    if (!food->active)
    {
        return;
    }

    DrawRectangle(
        food->position.x * CELL_SIZE + 3,
        food->position.y * CELL_SIZE + HUD_HEIGHT + 3,
        CELL_SIZE - 6,
        CELL_SIZE - 6,
        RED
    );
}

// Draw the current game state.
void game_draw(const GameState *game)
{
    if (game->status == MENU)
    {
        menu_draw();
        return;
    }

    ui_draw_board();

    ui_draw_score(game->score);

    DrawText(
        TextFormat("Best: %d", game->highScore),
        330,
        15,
        20,
        YELLOW
    );

    game_draw_snake(&game->snake);

    game_draw_food(&game->food);

    switch (game->status)
    {
        case PAUSED:
            ui_draw_pause();
            break;

        case GAME_OVER:
            ui_draw_game_over(
                game->score,
                game->highScore
            );
            break;

        case WON:
            ui_draw_victory(
                game->score,
                game->highScore
            );
            break;

        default:
            break;
    }
}
