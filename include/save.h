#ifndef GOMOKU_SAVE_H
#define GOMOKU_SAVE_H
#include <stdio.h>
#include "game.h"
#define SAVE_PATH "data/save.txt"
typedef struct {
    int row, col, count, result; /* -1: active, 0: draw, 1/2: winner */
    Move moves[MAX_MOVES];
} Snapshot;
int captureSnapshot(const GameState *game, Snapshot *s);
int writeSnapshot(FILE *fp, const Snapshot *s);
int readSnapshot(FILE *fp, Snapshot *s);
int restoreSnapshot(const Snapshot *s, GameState *game, int commit);
int saveGame(const GameState *game, const char *path);
int loadGame(GameState *game, const char *path);
#endif
