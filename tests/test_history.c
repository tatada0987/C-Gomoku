#include <assert.h>
#include <stdio.h>
#include "game.h"
#include "board.h"
#include "history.h"

static void testStack(void)
{
    MoveHistory h;
    Move m;
    initHistory(&h);
    assert(isHistoryEmpty(&h));
    assert(!popMove(&h, &m));
    assert(!peekMove(&h, &m));
    for (int i = 0; i < MAX_MOVES; ++i)
    {
        Move item = {i / BOARD_SIZE, i % BOARD_SIZE,
                     i % 2 ? WHITE : BLACK};
        assert(pushMove(&h, item));
    }
    assert(isHistoryFull(&h));
    assert(!pushMove(&h, (Move){0, 0, BLACK}));
    assert(peekMove(&h, &m));
    assert(h.top == MAX_MOVES - 1);
    for (int i = MAX_MOVES - 1; i >= 0; --i)
    {
        assert(popMove(&h, &m));
        assert(m.row == i / BOARD_SIZE);
        assert(m.col == i % BOARD_SIZE);
        assert(m.player == (i % 2 ? WHITE : BLACK));
    }
    assert(isHistoryEmpty(&h));
    assert(!popMove(&h, &m));
}

static int moveAt(GameState *g, int r, int c)
{
    g->cursorRow = r;
    g->cursorCol = c;
    return playMove(g);
}

static void testUndo(void)
{
    GameState g;
    initGame(&g);
    assert(!undoMove(&g));
    assert(moveAt(&g, 7, 7));
    assert(moveAt(&g, 7, 8));
    assert(!moveAt(&g, 7, 8));
    assert(g.history.top == 1 && g.moveCount == 2);
    assert(undoMove(&g));
    assert(board[7][8] == EMPTY && board[7][7] == BLACK);
    assert(g.currentPlayer == WHITE && g.moveCount == 1);
    assert(g.cursorRow == 7 && g.cursorCol == 8 && g.history.top == 0);
    assert(moveAt(&g, 8, 8));
    assert(undoMove(&g));
    assert(undoMove(&g));
    assert(g.currentPlayer == BLACK && g.moveCount == 0);
    assert(g.history.top == -1 && board[7][7] == EMPTY);
    assert(!undoMove(&g));
    assert(moveAt(&g, 0, 0));
    initGame(&g);
    assert(g.history.top == -1 && g.moveCount == 0 && board[0][0] == EMPTY);
}

static void testFinishedGame(void)
{
    GameState g;
    initGame(&g);
    for (int c = 0; c < 4; ++c)
    {
        assert(moveAt(&g, 0, c));
        assert(moveAt(&g, 2, c));
    }
    assert(moveAt(&g, 0, 4));
    assert(g.gameOver && g.winner == BLACK);
    assert(!undoMove(&g));
    assert(g.moveCount == 9 && g.history.top == 8);
    assert(board[0][4] == BLACK);
    initGame(&g);
    assert(!g.gameOver && isHistoryEmpty(&g.history));
}

int main(void)
{
    testStack();
    testUndo();
    testFinishedGame();
    puts("All history and undo tests passed.");
    return 0;
}
