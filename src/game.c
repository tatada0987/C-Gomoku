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

    game->gameOver = 0;
    game->winner = EMPTY;
    game->isDraw = 0;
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

// Count consecutive stones in one direction
int countDirection(
    int row, int col,
    int dRow, int dCol,
    int player)
{
    int count = 0;

    if (dRow == 0 && dCol == 0)
    {
        return 0;
    }

    row += dRow;
    col += dCol;

    while (row >= 0 && row < BOARD_SIZE &&
           col >= 0 && col < BOARD_SIZE)
    {
        if (board[row][col] != player)
        {
            break;
        }

        count++;

        row += dRow;
        col += dCol;
    }

    return count;
}

// Check the victory condition
int checkWin(int row, int col, int player)
{
    if (row < 0 || row >= BOARD_SIZE ||
        col < 0 || col >= BOARD_SIZE)
    {
        return 0;
    }

    if (player != BLACK && player != WHITE)
    {
        return 0;
    }

    if (board[row][col] != player)
    {
        return 0;
    }

    const int directions[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    for (int i = 0; i < 4; i++)
    {
        int dRow = directions[i][0];
        int dCol = directions[i][1];

        // Count the last placed stone
        int count = 1;

        // Search in the positive direction
        count += countDirection(
            row, col,
            dRow, dCol,
            player
        );

        // Search in the negative direction
        count += countDirection(
            row, col,
            -dRow, -dCol,
            player
        );

        if (count >= WIN_COUNT)
        {
            return 1;
        }
    }

    return 0;
}

// Check the draw condition
int checkDraw(const GameState *game)
{
    if (game->winner != EMPTY)
    {
        return 0;
    }

    return game->moveCount == BOARD_SIZE * BOARD_SIZE;
}

// Process the current player's move
int playMove(GameState *game)
{
    // Prevent moves after the game ends
    if (game->gameOver || !game->running)
    {
        return 0;
    }

    // Validate and place the stone
    if (!placeStone(
        game->cursorRow,
        game->cursorCol,
        game->currentPlayer))
    {
        return 0;
    }

    game->moveCount++;

    // Check for victory before changing turns
    if (checkWin(
        game->cursorRow,
        game->cursorCol,
        game->currentPlayer))
    {
        game->winner = game->currentPlayer;
        game->gameOver = 1;

        return 1;
    }

    // Check for a draw
    if (checkDraw(game))
    {
        game->isDraw = 1;
        game->gameOver = 1;

        return 1;
    }

    // Change turns if the game continues
    changeTurn(game);

    return 1;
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