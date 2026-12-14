#ifndef MENU_H
#define MENU_H

typedef enum
{
    MENU_NONE,
    MENU_NORMAL,
    MENU_HARD
} MenuSelection;

void menu_draw(void);

MenuSelection menu_input(void);

#endif
