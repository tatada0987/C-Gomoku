#ifndef GAME_H
#define GAME_H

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

} GameState;

// Initialize the game state
void initGame(GameState *game);

// Change the current player's turn
void changeTurn(GameState *game);

// Process the current player's move
int playMove(GameState *game);

// Return the current player's name
const char *getPlayerName(int player);

// Count consecutive stones in one direction
int countDirection(
    int row, int col,
    int dRow, int dCol,
    int player
);

// Check the victory condition
int checkWin(int row, int col, int player);

// Check the draw condition
int checkDraw(const GameState *game);

#endif