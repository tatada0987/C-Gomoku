#include <stdio.h>
#include <stdlib.h>
#include "menu.h"
#include "input.h"
#include "ui.h"
MenuOption showMainMenu(void)
{
    const char *options[] = {"Two Player Game", "Load Game", "Match History", "Game Rules", "Exit"};
    const MenuOption actions[] = {MENU_TWO_PLAYER, MENU_LOAD, MENU_RECORDS, MENU_RULES, MENU_EXIT};
    const int count = sizeof options / sizeof options[0];
    int selected = 0;
    for (;;) {
        uiFrame();
        uiTitle("G O M O K U  |  MAIN MENU");
        for (int i = 0; i < count; ++i) uiOption(options[i], i == selected);
        uiLine("Up/Down: Select | Enter: Confirm | ESC: Exit");
        uiFinish();
        switch (getInput()) {
            case KEY_UP: selected = (selected+count-1)%count; break;
            case KEY_DOWN: selected = (selected+1)%count; break;
            case KEY_ENTER: return actions[selected];
            case KEY_ESC: return MENU_EXIT;
        }
    }
}
void showRules(void)
{
    uiClear();
    uiTitle("GAME RULES");
    printf("15x15 board. Black moves first. Alternate valid moves.\n");
    printf("Five or more consecutive stones win in any of four axes.\nFull board without a winner is a draw.\n");
    printf("U: Undo during play. S: Save active match. ESC: Return to menu.\n");
    printf("Completed matches are recorded automatically.\nPress Enter or ESC to return.\n");
    for (;;) { int key = getInput(); if (key == KEY_ENTER || key == KEY_ESC) return; }
}
int askRestart(void)
{
    int selected = 0;
    printf("\nWould you like to play again?\nLeft/Right: Select | Enter: Confirm | ESC: Menu\n");
    for (;;) {
        printf("\r%s       ", selected ? " YES   [NO]" : "[YES]   NO"); fflush(stdout);
        switch (getInput()) {
            case KEY_UP: case KEY_DOWN: case KEY_LEFT: case KEY_RIGHT: selected = 1-selected; break;
            case KEY_ENTER: printf("\n"); return !selected;
            case KEY_ESC: printf("\n"); return 0;
        }
    }
}
