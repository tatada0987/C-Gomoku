#include <stdio.h>
#include <stdlib.h>

#include "board.h"
#include "input.h"
#include "game.h"
#include "menu.h"

// Display the main menu
MenuOption showMainMenu(void)
{
    const char *options[] = {
        "Two Player Game",
        "Game Rules",
        "Exit"
    };

    const MenuOption actions[] = {
        MENU_TWO_PLAYER,
        MENU_RULES,
        MENU_EXIT
    };

    const int optionCount = 3;

    int selected = 0;
    int key;

    while (1)
    {
        system("cls");

        printf("========================\n");
        printf("         GOMOKU         \n");
        printf("      FIVE IN A ROW     \n");
        printf("========================\n\n");

        for (int i = 0; i < optionCount; i++)
        {
            if (i == selected)
            {
                printf(" > %s\n", options[i]);
            }
            else
            {
                printf("   %s\n", options[i]);
            }
        }

        printf("\n========================\n");
        printf("Up/Down : Select Menu\n");
        printf("Enter   : Confirm\n");
        printf("ESC     : Exit\n");

        key = getInput();

        switch (key)
        {
            case KEY_UP:

                selected =
                    (selected + optionCount - 1)
                    % optionCount;

                break;

            case KEY_DOWN:

                selected =
                    (selected + 1) % optionCount;

                break;

            case KEY_ENTER:

                return actions[selected];

            case KEY_ESC:

                return MENU_EXIT;

            default:
                break;
        }
    }
}

// Display the game rules
void showRules(void)
{
    system("cls");

    printf("========================\n");
    printf("       GAME RULES       \n");
    printf("========================\n\n");

    printf("1. The board size is 15x15.\n");
    printf("2. Black moves first.\n");
    printf("3. Players alternate turns.\n");
    printf("4. Place stones on empty positions.\n");
    printf("5. Connect five or more stones to win.\n");
    printf("6. Horizontal, vertical, and diagonal lines count.\n");
    printf("7. A full board without a winner is a draw.\n");
    printf("8. Invalid moves do not change the turn.\n");
    printf("9. Press U to undo the most recent move.\n");
    printf("10. Undo is unavailable after the game ends.\n");

    printf("\nPress Enter or ESC to return.\n");

    while (1)
    {
        int key = getInput();

        if (key == KEY_ENTER || key == KEY_ESC)
        {
            return;
        }
    }
}

// Ask whether to restart the game
int askRestart(void)
{
    int selected = 0;
    int key;

    printf("\nWould you like to play again?\n");
    printf("Left/Right : Select\n");
    printf("Enter      : Confirm\n");
    printf("ESC        : Main Menu\n");

    while (1)
    {
        printf("\r%s        ",
               selected == 0
               ? "[YES]   NO"
               : " YES   [NO]");

        fflush(stdout);

        key = getInput();

        switch (key)
        {
            case KEY_LEFT:
            case KEY_RIGHT:
            case KEY_UP:
            case KEY_DOWN:

                selected = 1 - selected;
                break;

            case KEY_ENTER:

                printf("\n");
                return selected == 0;

            case KEY_ESC:

                printf("\n");
                return 0;

            default:
                break;
        }
    }
}