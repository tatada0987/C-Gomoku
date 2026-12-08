#ifndef GOMOKU_MENU_H
#define GOMOKU_MENU_H
typedef enum { MENU_EXIT = 0, MENU_TWO_PLAYER, MENU_RULES, MENU_LOAD, MENU_RECORDS } MenuOption;
MenuOption showMainMenu(void);
void showRules(void);
int askRestart(void);
#endif
