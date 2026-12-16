#ifndef TIMING_H
#define TIMING_H

#include "types.h"

void timing_init(GameState *game, int difficulty);

int timing_update(GameState *game, float deltaTime);

void timing_update_speed(GameState *game);

void timing_reset(GameState *game);

#endif
