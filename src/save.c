#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#ifdef _WIN32
#include <windows.h>
#endif
#include "save.h"
#include "board.h"

static int readInt(FILE *fp, int *value)
{
    char token[64], *end;
    if (fscanf(fp, "%63s", token) != 1) return 0;
    errno = 0;
    long n = strtol(token, &end, 10);
    if (errno || *end || n < INT_MIN || n > INT_MAX) return 0;
    *value = (int)n;
    return 1;
}
static int resultOf(const GameState *g)
{
    return !g->gameOver ? -1 : g->isDraw ? 0 : g->winner;
}
static int inside(int r, int c)
{
    return r >= 0 && r < BOARD_SIZE && c >= 0 && c < BOARD_SIZE;
}
int captureSnapshot(const GameState *g, Snapshot *s)
{
    if (!inside(g->cursorRow, g->cursorCol) || g->moveCount < 0 ||
        g->moveCount > MAX_MOVES || g->history.top != g->moveCount - 1)
        return 0;
    s->row = g->cursorRow; s->col = g->cursorCol;
    s->count = g->moveCount; s->result = resultOf(g);
    for (int i = 0; i < s->count; ++i) s->moves[i] = g->history.moves[i];
    return 1;
}
int writeSnapshot(FILE *fp, const Snapshot *s)
{
    if (fprintf(fp, "GOMOKU1\n%d %d %d %d\n", s->row, s->col,
                s->count, s->result) < 0) return 0;
    for (int i = 0; i < s->count; ++i) {
        Move m = s->moves[i];
        if (fprintf(fp, "%d %d %d\n", m.row, m.col, m.player) < 0) return 0;
    }
    return fprintf(fp, "END\n") >= 0;
}
int readSnapshot(FILE *fp, Snapshot *s)
{
    char tag[32];
    if (fscanf(fp, "%31s", tag) != 1 || strcmp(tag, "GOMOKU1") != 0) return 0;
    if (!readInt(fp, &s->row) || !readInt(fp, &s->col) ||
        !readInt(fp, &s->count) || !readInt(fp, &s->result)) return 0;
    if (!inside(s->row, s->col) || s->count < 0 || s->count > MAX_MOVES ||
        s->result < -1 || s->result > WHITE) return 0;
    for (int i = 0; i < s->count; ++i) {
        Move *m = &s->moves[i];
        if (!readInt(fp, &m->row) || !readInt(fp, &m->col) ||
            !readInt(fp, &m->player)) return 0;
    }
    return fscanf(fp, "%31s", tag) == 1 && strcmp(tag, "END") == 0;
}
/* Replay through normal game rules. Roll back the global board on failure
   or when validation only is requested. */
int restoreSnapshot(const Snapshot *s, GameState *game, int commit)
{
    int backup[BOARD_SIZE][BOARD_SIZE];
    GameState temp = {0};
    int ok = 1;
    if (!inside(s->row, s->col) || s->count < 0 || s->count > MAX_MOVES ||
        s->result < -1 || s->result > WHITE) return 0;
    memcpy(backup, board, sizeof backup);
    initGame(&temp);
    for (int i = 0; i < s->count; ++i) {
        Move m = s->moves[i];
        if (!inside(m.row, m.col) || m.player != temp.currentPlayer || temp.gameOver) {
            ok = 0; break;
        }
        temp.cursorRow = m.row; temp.cursorCol = m.col;
        if (!playMove(&temp)) { ok = 0; break; }
    }
    if (resultOf(&temp) != s->result) ok = 0;
    if (ok && commit) {
        temp.cursorRow = s->row; temp.cursorCol = s->col;
        *game = temp;
    } else {
        memcpy(board, backup, sizeof backup);
    }
    return ok;
}
int saveGame(const GameState *game, const char *path)
{
    Snapshot s;
    char tmp[1024];
    if (!captureSnapshot(game, &s) || s.result != -1 ||
        !restoreSnapshot(&s, NULL, 0)) return 0;
    int n = snprintf(tmp, sizeof tmp, "%s.tmp", path);
    if (n < 0 || (size_t)n >= sizeof tmp) return 0;
    FILE *fp = fopen(tmp, "w");
    if (!fp) return 0;
    int ok = writeSnapshot(fp, &s);
    if (fclose(fp) != 0) ok = 0;
    if (ok) {
#ifdef _WIN32
        ok = MoveFileExA(tmp, path, MOVEFILE_REPLACE_EXISTING) != 0;
#else
        ok = rename(tmp, path) == 0;
#endif
    }
    if (!ok) remove(tmp);
    return ok;
}
int loadGame(GameState *game, const char *path)
{
    Snapshot s;
    char extra[2];
    FILE *fp = fopen(path, "r");
    if (!fp) return 0;
    int ok = readSnapshot(fp, &s) && s.result == -1 &&
             fscanf(fp, "%1s", extra) == EOF && !ferror(fp);
    if (fclose(fp) != 0) ok = 0;
    return ok && restoreSnapshot(&s, game, 1);
}
