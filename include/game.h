#ifndef GAME_H
#define GAME_H

#include "types.h"

GameState *game_create(void);

void game_destroy(GameState *game);

int game_start(GameState *game, int difficulty);

void game_input(GameState *game);

void game_update(GameState *game, float deltaTime);

void game_draw(const GameState *game);

#endif
