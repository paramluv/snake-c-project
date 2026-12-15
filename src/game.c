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

void game_update(GameState *game, float deltaTime)
{
    // Gameplay mechanics will be connected
    // after the snake module is available.

    (void)game;
    (void)deltaTime;
}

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
