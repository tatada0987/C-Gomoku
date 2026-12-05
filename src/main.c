#include <stdio.h>
#include <stdlib.h>

#include "board.h"
#include "input.h"
#include "game.h"

int main(void)
{
    GameState game;
    int key;

    const char *message = "Place a stone.";

    // Initialize the game
    initGame(&game);

    // Main game loop
    while (game.running)
    {
        system("cls");

        printf("========================\n");
        printf("         GOMOKU         \n");
        printf("========================\n");

        printf("\nGame Mode: Two Player\n");

        if (!game.gameOver)
        {
            printf("Current Turn: %s\n",
                   getPlayerName(game.currentPlayer));
        }
        else
        {
            printf("Game Status: Finished\n");
        }

        // Display the board
        printBoard(
            game.cursorRow,
            game.cursorCol
        );

        // Display game information
        printf("\nCursor: (%d, %d)\n",
               game.cursorRow + 1,
               game.cursorCol + 1);

        printf("Move Count: %d\n",
               game.moveCount);

        // Display final game results
        if (game.gameOver)
        {
            printf("\n========================\n");
            printf("       GAME OVER        \n");
            printf("========================\n");

            if (game.isDraw)
            {
                printf("Result: DRAW!\n");
            }
            else
            {
                printf("Winner: %s\n",
                       getPlayerName(game.winner));
            }

            printf("Total Moves: %d\n",
                   game.moveCount);

            printf("\nPress ESC to exit.\n");

            key = getInput();

            if (key == KEY_ESC)
            {
                game.running = 0;
            }

            // Prevent further gameplay
            continue;
        }

        printf("\nArrow Keys : Move Cursor\n");
        printf("Enter      : Place Stone\n");
        printf("ESC        : Exit Game\n");

        printf("\n%s\n", message);

        // Read keyboard input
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

            case KEY_ESC:

                game.running = 0;

                break;

            default:
                break;
        }
    }

    printf("\nGame terminated.\n");

    return 0;
}