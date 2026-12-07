#ifndef HISTORY_H
#define HISTORY_H

#include "board.h"

#define MAX_MOVES (BOARD_SIZE * BOARD_SIZE)

// Store a single move
typedef struct
{
    int row;
    int col;
    int player;
} Move;

// Array-based move stack
typedef struct
{
    Move moves[MAX_MOVES];
    int top;
} MoveHistory;

void initHistory(MoveHistory *history);

int isHistoryEmpty(const MoveHistory *history);
int isHistoryFull(const MoveHistory *history);

int pushMove(MoveHistory *history, Move move);
int popMove(MoveHistory *history, Move *move);
int peekMove(const MoveHistory *history, Move *move);

#endif