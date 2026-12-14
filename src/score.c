
#include "score.h"
#include <stdio.h>
#include <limits.h>
#include <ctype.h>

#define SCORE_FILE "highscore.txt"

bool score_save(int highScore)
{
    if (highScore < 0)
    {
        return false;
    }

    FILE *file = fopen(SCORE_FILE, "w");

    if (file == NULL)
    {
        return false;
    }

    bool success = fprintf(file, "%d\n", highScore) >= 0;

    if (fclose(file) != 0)
    {
        success = false;
    }

    return success;
}

int score_load(void)
{
    FILE *file = fopen(SCORE_FILE, "r");

    if (file == NULL)
    {
        return 0;
    }

    int score = 0;
    int ch;
    bool hasDigits = false;

    ch = fgetc(file);

    while (ch >= '0' && ch <= '9')
    {
        int digit = ch - '0';

        if (score > (INT_MAX - digit) / 10)
        {
            fclose(file);
            return 0;
        }

        score = score * 10 + digit;
        hasDigits = true;

        ch = fgetc(file);
    }

    while (ch != EOF && isspace(ch))
    {
        ch = fgetc(file);
    }

    bool valid = hasDigits && ch == EOF && !ferror(file);

    fclose(file);

    if (!valid)
    {
        return 0;
    }

    return score;
}

