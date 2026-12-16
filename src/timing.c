#include "timing.h"
#include "config.h"
#include "menu.h"

void timing_init(GameState *game, int difficulty)
{
    game->difficulty = difficulty;
    game->moveTimer = 0.0f;

    if (difficulty == MENU_HARD)
    {
        game->moveInterval = HARD_INTERVAL;
    }
    else
    {
        game->moveInterval = NORMAL_INTERVAL;
    }
}

int timing_update(GameState *game, float deltaTime)
{
    if (game->status != PLAYING)
    {
        return 0;
    }

    game->moveTimer += deltaTime;

    if (game->moveTimer >= game->moveInterval)
    {
        game->moveTimer -= game->moveInterval;
        return 1;
    }

    return 0;
}

void timing_update_speed(GameState *game)
{
    float initialInterval;

    if (game->difficulty == MENU_HARD)
    {
        initialInterval = HARD_INTERVAL;
    }
    else
    {
        initialInterval = NORMAL_INTERVAL;
    }

    int level = game->score / FOODS_PER_LEVEL;

    game->moveInterval =
        initialInterval - level * SPEED_INCREMENT;

    if (game->moveInterval < MIN_INTERVAL)
    {
        game->moveInterval = MIN_INTERVAL;
    }
}

void timing_reset(GameState *game)
{
    game->moveTimer = 0.0f;
}
