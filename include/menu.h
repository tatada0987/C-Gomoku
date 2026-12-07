#ifndef GOMOKU_MENU_H
#define GOMOKU_MENU_H

typedef enum
{
    MENU_EXIT = 0,
    MENU_TWO_PLAYER,
    MENU_RULES
} MenuOption;

// Display the main menu
MenuOption showMainMenu(void);

// Display the game rules
void showRules(void);

// Ask whether to restart the game
int askRestart(void);

#endif