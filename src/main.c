#include "raylib.h"
#include "config.h"

int main(void)
{
    InitWindow(
        GRID_WIDTH * CELL_SIZE,
        GRID_HEIGHT * CELL_SIZE + HUD_HEIGHT,
        "Snake"
    );

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(BLACK);

        DrawText("Score: 0", 10, 15, 20, WHITE);

        for (int y = 0; y < GRID_HEIGHT; y++)
        {
            for (int x = 0; x < GRID_WIDTH; x++)
            {
                DrawRectangleLines(
                    x * CELL_SIZE,
                    y * CELL_SIZE + HUD_HEIGHT,
                    CELL_SIZE,
                    CELL_SIZE,
                    DARKGRAY
                );
            }
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}