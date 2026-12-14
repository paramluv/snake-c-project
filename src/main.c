
#include "raylib.h"
#include "config.h"
#include "ui.h"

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

        ui_draw_board();
        ui_draw_score(0);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
