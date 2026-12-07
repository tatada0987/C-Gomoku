#include "history.h"

// Initialize the move stack
void initHistory(MoveHistory *history)
{
    history->top = -1;
}

// Check whether the stack is empty
int isHistoryEmpty(const MoveHistory *history)
{
    return history->top == -1;
}

// Check whether the stack is full
int isHistoryFull(const MoveHistory *history)
{
    return history->top >= MAX_MOVES - 1;
}

// Push a move onto the stack
int pushMove(MoveHistory *history, Move move)
{
    if (isHistoryFull(history))
    {
        return 0;
    }

    history->top++;

    history->moves[history->top] = move;

    return 1;
}

// Pop the most recent move
int popMove(MoveHistory *history, Move *move)
{
    if (isHistoryEmpty(history))
    {
        return 0;
    }

    *move = history->moves[history->top];

    history->top--;

    return 1;
}

// Read the most recent move without removing it
int peekMove(const MoveHistory *history, Move *move)
{
    if (isHistoryEmpty(history))
    {
        return 0;
    }

    *move = history->moves[history->top];

    return 1;
}