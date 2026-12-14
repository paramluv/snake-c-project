#include "raylib.h"
#include "menu.h"
#include "config.h"
#include <stdio.h>

int main(void)
{
    InitWindow(
        GRID_WIDTH * CELL_SIZE,
        GRID_HEIGHT * CELL_SIZE + HUD_HEIGHT,
        "Snake - Menu Test"
    );

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        MenuSelection selection = menu_input();

        if (selection == MENU_NORMAL)
        {
            printf("Normal selected: %.2f seconds\n",
                   NORMAL_INTERVAL);
        }

        if (selection == MENU_HARD)
        {
            printf("Hard selected: %.2f seconds\n",
                   HARD_INTERVAL);
        }

        BeginDrawing();

        ClearBackground(BLACK);

        menu_draw();

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
