#ifndef UI_H
#define UI_H

void ui_draw_board(void);
void ui_draw_score(int score);

void ui_draw_pause(void);
void ui_draw_game_over(int score, int highScore);
void ui_draw_victory(int score, int highScore);

#endif
