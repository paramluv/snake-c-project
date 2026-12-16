#include "raylib.h"
#include "config.h"
#include "ui.h"

int main(void)
{
    InitWindow(
        GRID_WIDTH * CELL_SIZE,
        GRID_HEIGHT * CELL_SIZE + HUD_HEIGHT,
        "Snake - UI Test"
    );

    SetTargetFPS(60);

    int screen = 0;
    int score = 15;
    int highScore = 30;

    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_ZERO))
            screen = 0;

        if (IsKeyPressed(KEY_ONE))
            screen = 1;

        if (IsKeyPressed(KEY_TWO))
            screen = 2;

        if (IsKeyPressed(KEY_THREE))
            screen = 3;

        BeginDrawing();

        ClearBackground(BLACK);

        ui_draw_board();
        ui_draw_score(score);

        switch (screen)
        {
            case 1:
                ui_draw_pause();
                break;

            case 2:
                ui_draw_game_over(score, highScore);
                break;

            case 3:
                ui_draw_victory(score, highScore);
                break;

            default:
                break;
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}