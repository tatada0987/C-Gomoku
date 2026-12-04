#include <stdio.h>
#include "board.h"

// Define the game board
int board[BOARD_SIZE][BOARD_SIZE];

// Initialize the board
void initBoard(void)
{
    for (int row = 0; row < BOARD_SIZE; row++)
    {
        for (int col = 0; col < BOARD_SIZE; col++)
        {
            board[row][col] = EMPTY;
        }
    }
}

// Display the board and cursor
void printBoard(int cursorRow, int cursorCol)
{
    printf("\n   ");

    // Display column numbers
    for (int col = 0; col < BOARD_SIZE; col++)
    {
        printf("%2d ", col + 1);
    }

    printf("\n");

    for (int row = 0; row < BOARD_SIZE; row++)
    {
        // Display row numbers
        printf("%2d ", row + 1);

        for (int col = 0; col < BOARD_SIZE; col++)
        {
            char symbol;

            if (board[row][col] == BLACK)
            {
                symbol = 'X';
            }
            else if (board[row][col] == WHITE)
            {
                symbol = 'O';
            }
            else
            {
                symbol = '+';
            }

            // Highlight the current cursor position
            if (row == cursorRow && col == cursorCol)
            {
                printf("[%c]", symbol);
            }
            else
            {
                printf(" %c ", symbol);
            }
        }

        printf("\n");
    }

    printf("\n");
    printf("X : Black Stone\n");
    printf("O : White Stone\n");
    printf("[ ] : Cursor Position\n");
}

// Place a stone on the board
int placeStone(int row, int col, int player)
{
    // Check board boundaries
    if (row < 0 || row >= BOARD_SIZE ||
        col < 0 || col >= BOARD_SIZE)
    {
        return 0;
    }

    // Check whether the position is occupied
    if (board[row][col] != EMPTY)
    {
        return 0;
    }

    // Check the stone type
    if (player != BLACK && player != WHITE)
    {
        return 0;
    }

    board[row][col] = player;

    return 1;
}