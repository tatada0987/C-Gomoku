#ifndef GAME_H
#define GAME_H

#include "history.h"

#define WIN_COUNT 5

typedef struct
{
    int cursorRow;
    int cursorCol;
    int currentPlayer;
    int moveCount;
    int running;

    int gameOver;
    int winner;
    int isDraw;

    MoveHistory history;

} GameState;

void initGame(GameState *game);

void changeTurn(GameState *game);

int playMove(GameState *game);

// Undo the most recent move
int undoMove(GameState *game);

const char *getPlayerName(int player);

int countDirection(
    int row, int col,
    int dRow, int dCol,
    int player
);

int checkWin(int row, int col, int player);

int checkDraw(const GameState *game);

#endif