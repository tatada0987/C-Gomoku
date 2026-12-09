#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <errno.h>
#include <limits.h>
#include "records.h"
#include "board.h"
#include "input.h"
#include "ui.h"

/* index is zero-based; -1 requests statistics only. */
int readRecords(const char *path, MatchStats *stats, int index, MatchRecord *selected)
{
    FILE *fp = fopen(path, "r");
    *stats = (MatchStats){0};
    if (!fp) return errno == ENOENT && index < 0;
    MatchRecord r = {0};
    char tag[32];
    int rc, ok = 1;
    while ((rc = fscanf(fp, "%31s", tag)) == 1) {
        if (strcmp(tag, "MATCH1") || fscanf(fp, "%31s", r.date) != 1 ||
            !readSnapshot(fp, &r.game) || r.game.result < 0 ||
            !restoreSnapshot(&r.game, NULL, 0) || stats->total == INT_MAX) {
            ok = 0; break;
        }
        if (stats->total == index && selected) *selected = r;
        ++stats->total;
        if (r.game.result == BLACK) ++stats->black;
        else if (r.game.result == WHITE) ++stats->white;
        else ++stats->draws;
    }
    if (ferror(fp)) ok = 0;
    if (fclose(fp) != 0) ok = 0;
    return ok && (index < 0 || index < stats->total);
}
int appendRecord(const GameState *game, const char *path)
{
    Snapshot s;
    MatchStats stats;
    if (!captureSnapshot(game, &s) || s.result < 0 ||
        !restoreSnapshot(&s, NULL, 0) || !readRecords(path, &stats, -1, NULL)) return 0;
    time_t now = time(NULL);
    struct tm *local = localtime(&now);
    char date[32];
    if (!local || !strftime(date, sizeof date, "%Y-%m-%dT%H:%M:%S", local)) return 0;
    FILE *fp = fopen(path, "a");
    if (!fp) return 0;
    int ok = fprintf(fp, "MATCH1 %s\n", date) >= 0 && writeSnapshot(fp, &s);
    if (fclose(fp) != 0) ok = 0;
    return ok;
}
static const char *resultName(int result)
{
    return result == BLACK ? "BLACK" : result == WHITE ? "WHITE" : "DRAW";
}
static void replay(const MatchRecord *r)
{
    int backup[BOARD_SIZE][BOARD_SIZE];
    int step = 0;
    memcpy(backup, board, sizeof backup);
    for (;;) {
        initBoard();
        for (int i = 0; i < step; ++i) {
            Move m = r->game.moves[i];
            placeStone(m.row, m.col, m.player);
        }
        uiFrame();
        uiTitle("MATCH REPLAY");
        uiLine("%s | Result: %s", r->date, resultName(r->game.result));
        uiLine("Move: %d / %d", step, r->game.count);
        int row = step ? r->game.moves[step-1].row : -1;
        int col = step ? r->game.moves[step-1].col : -1;
        uiBoard(-1, -1, row, col, step == r->game.count ? r->game.result : EMPTY);
        uiLine("Left/Right: Previous/Next | ESC: Return");
        uiFinish();
        int key = getInput();
        if (key == KEY_ESC) break;
        if (key == KEY_LEFT && step > 0) --step;
        if (key == KEY_RIGHT && step < r->game.count) ++step;
    }
    memcpy(board, backup, sizeof backup);
}
void showRecords(void)
{
    MatchStats stats;
    MatchRecord selected;
    int index = 0;
    for (;;) {
        uiClear();
        uiTitle("MATCH HISTORY");
        if (!readRecords(RECORDS_PATH, &stats, -1, NULL)) {
            printf("Cannot read match history. Check the file.\nPress ESC to return.\n");
            while (getInput() != KEY_ESC) {} return;
        }
        printf("Total: %d | Black: %d | White: %d | Draws: %d\n",
               stats.total, stats.black, stats.white, stats.draws);
        if (!stats.total) {
            printf("No completed matches. Press ESC to return.\n");
            while (getInput() != KEY_ESC) {} return;
        }
        if (index >= stats.total) index = stats.total - 1;
        if (!readRecords(RECORDS_PATH, &stats, index, &selected)) return;
        printf("\nMatch %d / %d\nDate: %s\nResult: %s\nMoves: %d\n",
               index+1, stats.total, selected.date, resultName(selected.game.result), selected.game.count);
        printf("Up/Down: Select | Enter: Replay | ESC: Return\n");
        int key = getInput();
        if (key == KEY_ESC) return;
        if (key == KEY_UP && index > 0) --index;
        if (key == KEY_DOWN && index < stats.total-1) ++index;
        if (key == KEY_ENTER) replay(&selected);
    }
}
