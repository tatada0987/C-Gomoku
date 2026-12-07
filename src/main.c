#include <stdio.h>
#include <stdlib.h>

#include "board.h"
#include "input.h"
#include "game.h"
#include "menu.h"

// Display the game screen
static void displayGame(
    const GameState *game,
    const char *message)
{
    system("cls");

    printf("========================\n");
    printf("         GOMOKU         \n");
    printf("========================\n");

    printf("\nGame Mode: Two Player\n");

    if (!game->gameOver)
    {
        printf("Current Turn: %s\n",
               getPlayerName(game->currentPlayer));
    }
    else
    {
        printf("Game Status: Finished\n");
    }

    printBoard(
        game->cursorRow,
        game->cursorCol
    );

    printf("\nCursor: (%d, %d)\n",
           game->cursorRow + 1,
           game->cursorCol + 1);

    printf("Move Count: %d\n",
           game->moveCount);

    if (!game->gameOver)
    {
        printf("\nArrow Keys : Move Cursor\n");
    printf("Enter      : Place Stone\n");
    printf("U          : Undo Last Move\n");
    printf("ESC        : Main Menu\n");

        printf("\n%s\n", message);
    }
}

// Display the final result
static void displayResult(const GameState *game)
{
    printf("\n========================\n");
    printf("       GAME OVER        \n");
    printf("========================\n");

    if (game->isDraw)
    {
        printf("Result: DRAW!\n");
    }
    else
    {
        printf("Winner: %s\n",
               getPlayerName(game->winner));
    }

    printf("Total Moves: %d\n",
           game->moveCount);
}

// Run a local two-player game
static void playGame(void)
{
    GameState game;
    int key;

    const char *message = "Place a stone.";

    initGame(&game);

    while (game.running)
    {
        displayGame(&game, message);

        // Handle the end of a match
        if (game.gameOver)
        {
            displayResult(&game);

            if (askRestart())
            {
                // Reset all game data
                initGame(&game);

                message = "New game started!";

                continue;
            }

            // Return to the main menu
            return;
        }

        key = getInput();

        switch (key)
        {
            case KEY_UP:
            case KEY_DOWN:
            case KEY_LEFT:
            case KEY_RIGHT:

                moveCursor(
                    key,
                    &game.cursorRow,
                    &game.cursorCol
                );

                message = "Place a stone.";

                break;

            case KEY_ENTER:

                if (playMove(&game))
                {
                    message =
                        "Stone placed successfully.";
                }
                else
                {
                    message =
                        "Invalid move! Try again.";
                }

                break;

            case KEY_UNDO:

                if (undoMove(&game))
                {
                     message = "Last move has been undone.";
                }
                else
                {
                    message = "No move to undo!";
                }

                    break;

            case KEY_ESC:

                game.running = 0;

                break;

                default:
                break;
        }
    }
}

// Application entry point
int main(void)
{
    while (1)
    {
        MenuOption option = showMainMenu();

        switch (option)
        {
            case MENU_TWO_PLAYER:

                playGame();
                break;

            case MENU_RULES:

                showRules();
                break;

            case MENU_EXIT:

                system("cls");

                printf("========================\n");
                printf("Thank you for playing!\n");
                printf("========================\n");

                return 0;

            default:
                break;
        }
    }
}