#ifndef GAME_H
#define GAME_H

typedef struct
{
    int cursorRow;
    int cursorCol;
    int currentPlayer;
    int moveCount;
    int running;
} GameState;

// Initialize the game state
void initGame(GameState *game);

// Change the current player's turn
void changeTurn(GameState *game);

// Process the current player's move
int playMove(GameState *game);

// Return the current player's name
const char *getPlayerName(int player);

#endif