#ifndef BOARD_H
#define BOARD_H

#define BOARD_SIZE 15

#define EMPTY 0
#define BLACK 1
#define WHITE 2

extern int board[BOARD_SIZE][BOARD_SIZE];

void initBoard(void);
void printBoard(int cursorRow, int cursorCol);

int placeStone(int row, int col, int player);

#endif