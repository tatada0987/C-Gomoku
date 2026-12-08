#ifndef GOMOKU_RECORDS_H
#define GOMOKU_RECORDS_H
#include "save.h"
#define RECORDS_PATH "data/records.txt"
typedef struct { int total, black, white, draws; } MatchStats;
typedef struct { char date[32]; Snapshot game; } MatchRecord;
int appendRecord(const GameState *game, const char *path);
int readRecords(const char *path, MatchStats *stats, int index, MatchRecord *selected);
void showRecords(void);
#endif
