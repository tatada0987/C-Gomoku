#include "game.h"
#include "board.h"

// Initialize the game state
void initGame(GameState *game)
{
    initBoard();

    game->cursorRow = BOARD_SIZE / 2;
    game->cursorCol = BOARD_SIZE / 2;

    game->currentPlayer = BLACK;
    game->moveCount = 0;
    game->running = 1;
}

// Change the current player's turn
void changeTurn(GameState *game)
{
    if (game->currentPlayer == BLACK)
    {
        game->currentPlayer = WHITE;
    }
    else
    {
        game->currentPlayer = BLACK;
    }
}

// Process the current player's move
int playMove(GameState *game)
{
    if (placeStone(
        game->cursorRow,
        game->cursorCol,
        game->currentPlayer))
    {
        game->moveCount++;

        changeTurn(game);

        return 1;
    }

    return 0;
}

// Return the current player's name
const char *getPlayerName(int player)
{
    if (player == BLACK)
    {
        return "Player 1 (BLACK)";
    }
    else if (player == WHITE)
    {
        return "Player 2 (WHITE)";
    }

    return "Unknown Player";
}