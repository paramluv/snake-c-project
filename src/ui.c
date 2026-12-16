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
void ui_draw_pause(void)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    DrawRectangle(0, 0, width, height, Fade(BLACK, 0.75f));

    DrawText(
        "PAUSED",
        (width - MeasureText("PAUSED", 40)) / 2,
        height / 2 - 50,
        40,
        YELLOW
    );

    DrawText(
        "Press P to resume",
        (width - MeasureText("Press P to resume", 20)) / 2,
        height / 2 + 10,
        20,
        WHITE
    );

    DrawText(
        "Press ESC to exit",
        (width - MeasureText("Press ESC to exit", 20)) / 2,
        height / 2 + 40,
        20,
        WHITE
    );
}
void ui_draw_game_over(int score, int highScore)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    DrawRectangle(0, 0, width, height, Fade(BLACK, 0.90f));

    const char *scoreText = TextFormat("Final score: %d", score);
    const char *highScoreText = TextFormat("High score: %d", highScore);

    DrawText(
        "GAME OVER",
        (width - MeasureText("GAME OVER", 40)) / 2,
        height / 2 - 150,
        40,
        RED
    );

    DrawText(
        scoreText,
        (width - MeasureText(scoreText, 25)) / 2,
        height / 2 - 65,
        25,
        WHITE
    );

    DrawText(
        highScoreText,
        (width - MeasureText(highScoreText, 25)) / 2,
        height / 2 - 25,
        25,
        YELLOW
    );

    DrawText(
        "Press R to restart",
        (width - MeasureText("Press R to restart", 20)) / 2,
        height / 2 + 65,
        20,
        GREEN
    );

    DrawText(
        "Press ESC to exit",
        (width - MeasureText("Press ESC to exit", 20)) / 2,
        height / 2 + 105,
        20,
        GRAY
    );
}
void ui_draw_victory(int score, int highScore)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    DrawRectangle(0, 0, width, height, Fade(BLACK, 0.90f));

    const char *scoreText = TextFormat("Final score: %d", score);
    const char *highScoreText = TextFormat("High score: %d", highScore);

    DrawText(
        "YOU WIN!",
        (width - MeasureText("YOU WIN!", 40)) / 2,
        height / 2 - 160,
        40,
        GREEN
    );

    DrawText(
        "You filled the entire board!",
        (width - MeasureText("You filled the entire board!", 20)) / 2,
        height / 2 - 100,
        20,
        WHITE
    );

    DrawText(
        scoreText,
        (width - MeasureText(scoreText, 25)) / 2,
        height / 2 - 45,
        25,
        WHITE
    );

    DrawText(
        highScoreText,
        (width - MeasureText(highScoreText, 25)) / 2,
        height / 2 - 5,
        25,
        YELLOW
    );

    DrawText(
        "Press R to restart",
        (width - MeasureText("Press R to restart", 20)) / 2,
        height / 2 + 75,
        20,
        GREEN
    );

    DrawText(
        "Press ESC to exit",
        (width - MeasureText("Press ESC to exit", 20)) / 2,
        height / 2 + 115,
        20,
        GRAY
    );
}
