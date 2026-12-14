#include "raylib.h"
#include "menu.h"
#include "config.h"

static void draw_centered_text(const char *text, int y,
                               int fontSize, Color color)
{
    int screenWidth = GRID_WIDTH * CELL_SIZE;
    int textWidth = MeasureText(text, fontSize);
    int x = (screenWidth - textWidth) / 2;

    DrawText(text, x, y, fontSize, color);
}

void menu_draw(void)
{
    draw_centered_text("SNAKE", 70, 60, GREEN);

    draw_centered_text("SELECT DIFFICULTY", 160, 25, WHITE);

    DrawRectangleLines(70, 210, 360, 60, GREEN);
    draw_centered_text("[1] NORMAL", 228, 25, GREEN);

    DrawRectangleLines(70, 290, 360, 60, RED);
    draw_centered_text("[2] HARD", 308, 25, RED);

    draw_centered_text("Arrow keys / WASD - Move", 390, 20, WHITE);
    draw_centered_text("P - Pause", 425, 20, WHITE);
    draw_centered_text("ESC - Exit", 460, 20, GRAY);
}

MenuSelection menu_input(void)
{
    if (IsKeyPressed(KEY_ONE))
    {
        return MENU_NORMAL;
    }

    if (IsKeyPressed(KEY_TWO))
    {
        return MENU_HARD;
    }

    return MENU_NONE;
}
