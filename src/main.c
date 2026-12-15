#include <stdio.h>
#include <stdlib.h>

#include "raylib.h"
#include "config.h"
#include "game.h"

int main(void)
{
    InitWindow(
        GRID_WIDTH * CELL_SIZE,
        GRID_HEIGHT * CELL_SIZE + HUD_HEIGHT,
        "Snake"
    );

    SetTargetFPS(60);

    GameState *game = game_create();

    if (game == NULL)
    {
        fprintf(stderr, "Failed to create game.\n");

        CloseWindow();

        return EXIT_FAILURE;
    }

    while (!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();

        game_input(game);

        game_update(game, deltaTime);

        BeginDrawing();

        ClearBackground(BLACK);

        game_draw(game);

        EndDrawing();
    }

    game_destroy(game);

    CloseWindow();

    return EXIT_SUCCESS;
}
