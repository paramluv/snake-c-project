#include <stdio.h>
#include <assert.h>
#include <math.h>

#include "timing.h"
#include "config.h"
#include "menu.h"

int main(void)
{
    GameState game = {0};

    game.status = PLAYING;

    // Test 1: Normal difficulty
    timing_init(&game, MENU_NORMAL);

    assert(fabsf(game.moveInterval - NORMAL_INTERVAL) < 0.0001f);

    printf("Test 1: Normal difficulty - PASS\n");

    // Test 2: Hard difficulty
    timing_init(&game, MENU_HARD);

    assert(fabsf(game.moveInterval - HARD_INTERVAL) < 0.0001f);

    printf("Test 2: Hard difficulty - PASS\n");

    // Test 3: Movement timing
    timing_init(&game, MENU_NORMAL);

    assert(timing_update(&game, 0.10f) == 0);
    assert(timing_update(&game, 0.11f) == 1);

    printf("Test 3: Movement timing - PASS\n");

    // Test 4: Speed progression
    game.score = 5;

    timing_update_speed(&game);

    assert(fabsf(game.moveInterval - 0.18f) < 0.0001f);

    printf("Test 4: Speed progression - PASS\n");

    // Test 5: Minimum movement interval
    game.score = 100;

    timing_update_speed(&game);

    assert(fabsf(game.moveInterval - MIN_INTERVAL) < 0.0001f);

    printf("Test 5: Minimum interval - PASS\n");

    // Test 6: Pause behaviour
    timing_reset(&game);

    game.status = PAUSED;

    assert(timing_update(&game, 1.0f) == 0);
    assert(game.moveTimer == 0.0f);

    printf("Test 6: Pause behaviour - PASS\n");

    // Test 7: Timer reset
    game.moveTimer = 0.05f;

    timing_reset(&game);

    assert(game.moveTimer == 0.0f);

    printf("Test 7: Timer reset - PASS\n");

    printf("\nAll timing tests passed!\n");

    return 0;
}
