#include <assert.h>
#include <stdio.h>
#include "board.h"
#include "game.h"

static void testDirections(void)
{
    const int dirs[4][2] = {{0,1},{1,0},{1,1},{1,-1}};
    for (int p = BLACK; p <= WHITE; p++)
    {
        for (int i = 0; i < 4; i++)
        {
            int dr = dirs[i][0], dc = dirs[i][1];
            initBoard();
            for (int k = -2; k <= 2; k++)
                assert(placeStone(7 + k*dr, 7 + k*dc, p));
            assert(checkWin(7, 7, p));
            board[7 + 2*dr][7 + 2*dc] = EMPTY;
            assert(!checkWin(7, 7, p));
        }
    }
}

static void testEdgesAndGaps(void)
{
    initBoard();
    for (int c = 0; c < 6; c++)
        assert(placeStone(0, c, BLACK));
    assert(checkWin(0, 0, BLACK));
    board[0][2] = WHITE;
    assert(!checkWin(0, 0, BLACK));
    assert(!checkWin(-1, 0, BLACK));
    assert(!checkWin(0, BOARD_SIZE, BLACK));
    assert(!checkWin(0, 0, EMPTY));
    assert(!checkWin(0, 0, WHITE));
    assert(!checkWin(1, 1, BLACK));
    initBoard();
    for (int k = 0; k < 5; k++)
        assert(placeStone(k, 14-k, WHITE));
    assert(checkWin(0, 14, WHITE));
}

static int moveAt(GameState *g, int r, int c)
{
    g->cursorRow = r;
    g->cursorCol = c;
    return playMove(g);
}

static void testGameFlow(void)
{
    GameState g;
    initGame(&g);
    assert(g.currentPlayer == BLACK && g.moveCount == 0);
    assert(g.running && !g.gameOver && !g.isDraw && g.winner == EMPTY);
    assert(moveAt(&g, 0, 0));
    assert(g.currentPlayer == WHITE && g.moveCount == 1);
    assert(!moveAt(&g, 0, 0));
    assert(g.currentPlayer == WHITE && g.moveCount == 1);
    for (int c = 0; c < 4; c++)
    {
        assert(moveAt(&g, 2, c));
        assert(moveAt(&g, 0, c+1));
    }
    assert(g.gameOver && g.winner == BLACK && !g.isDraw);
    assert(g.currentPlayer == BLACK && g.moveCount == 9);
    assert(!moveAt(&g, 3, 3));
    assert(board[3][3] == EMPTY && g.moveCount == 9);
    initGame(&g);
    assert(!g.gameOver && g.winner == EMPTY && board[0][0] == EMPTY);
}

static void testDrawAndPriority(void)
{
    GameState g;
    initGame(&g);
    // Full-board pattern with no five consecutive equal stones.
    for (int r = 0; r < BOARD_SIZE; r++)
        for (int c = 0; c < BOARD_SIZE; c++)
            board[r][c] = ((r + c/2) % 2 == 0) ? BLACK : WHITE;
    for (int r = 0; r < BOARD_SIZE; r++)
        for (int c = 0; c < BOARD_SIZE; c++)
            assert(!checkWin(r, c, board[r][c]));
    board[14][13] = EMPTY;
    g.moveCount = BOARD_SIZE * BOARD_SIZE - 1;
    g.currentPlayer = BLACK;
    assert(!checkDraw(&g));
    assert(moveAt(&g, 14, 13));
    assert(g.gameOver && g.isDraw && g.winner == EMPTY);
    assert(g.moveCount == BOARD_SIZE * BOARD_SIZE);
    assert(!moveAt(&g, 0, 0));
    // Synthetic fixture: a winning final move must take priority over a draw.
    initGame(&g);
    for (int r = 0; r < BOARD_SIZE; r++)
        for (int c = 0; c < BOARD_SIZE; c++)
            board[r][c] = ((r + c/2) % 2 == 0) ? BLACK : WHITE;
    for (int c = 9; c < 13; c++) board[14][c] = BLACK;
    board[14][13] = EMPTY;
    g.moveCount = BOARD_SIZE * BOARD_SIZE - 1;
    g.currentPlayer = BLACK;
    assert(moveAt(&g, 14, 13));
    assert(g.gameOver && g.winner == BLACK && !g.isDraw);
    assert(!checkDraw(&g));
}

int main(void)
{
    testDirections();
    testEdgesAndGaps();
    testGameFlow();
    testDrawAndPriority();
    puts("All game logic tests passed.");
    return 0;
}
