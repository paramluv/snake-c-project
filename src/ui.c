
#include "raylib.h"
#include "config.h"
#include "ui.h"

void ui_draw_board(void)
{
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
}

void ui_draw_score(int score)
{
    DrawText(
        TextFormat("Score: %d", score),
        10,
        15,
        20,
        WHITE
    );
}
