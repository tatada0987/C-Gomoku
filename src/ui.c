#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include "ui.h"
#include "board.h"
#ifdef _WIN32
#include <windows.h>
static HANDLE output;
static DWORD oldMode;
static UINT oldCP;
static int modeChanged;
#endif
static int vt, unicodeStones, homeRedraw;

void uiInit(void)
{
#ifdef _WIN32
    output = GetStdHandle(STD_OUTPUT_HANDLE);
    if (GetConsoleMode(output, &oldMode) &&
        SetConsoleMode(output, oldMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING)) {
        vt = modeChanged = 1;
        oldCP = GetConsoleOutputCP();
        unicodeStones = !getenv("GOMOKU_ASCII") && SetConsoleOutputCP(CP_UTF8);
    }
#endif
}
void uiShutdown(void)
{
    if (vt) { fputs("\x1b[0m", stdout); fflush(stdout); }
#ifdef _WIN32
    if (modeChanged) {
        SetConsoleMode(output, oldMode);
        if (unicodeStones && oldCP) SetConsoleOutputCP(oldCP);
    }
#endif
}
void uiClear(void)
{
    fflush(stdout);
    if (vt) fputs("\x1b[2J\x1b[H", stdout);
#ifdef _WIN32
    else system("cls");
#endif
    fflush(stdout);
}
void uiFrame(void)
{
    homeRedraw = 0;
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO info;
    if (vt && GetConsoleScreenBufferInfo(output, &info) &&
        info.srWindow.Right - info.srWindow.Left + 1 >= 72 &&
        info.srWindow.Bottom - info.srWindow.Top + 1 >= 36)
        homeRedraw = 1;
#endif
    if (homeRedraw) fputs("\x1b[H", stdout);
    else uiClear();
}
void uiFinish(void)
{
    if (vt) fputs("\x1b[J", stdout);
    fflush(stdout);
}
static void endLine(void)
{
    if (vt) fputs("\x1b[K", stdout);
    putchar('\n');
}
void uiLine(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    vprintf(format, args);
    va_end(args);
    endLine();
}
static void style(const char *code) { if (vt) fputs(code, stdout); }
void uiTitle(const char *title)
{
    style("\x1b[1;33m");
    uiLine("============================================================");
    uiLine("  %s", title);
    uiLine("============================================================");
    style("\x1b[0m");
}
void uiOption(const char *label, int selected)
{
    if (selected) style("\x1b[1;36m");
    uiLine("  %s %s", selected ? ">" : " ", label);
    style("\x1b[0m");
}
static int inside(int r, int c)
{
    return r >= 0 && r < BOARD_SIZE && c >= 0 && c < BOARD_SIZE;
}
/* A stone is highlighted if it belongs to any winning line. */
int uiWinningCell(int row, int col, int winner)
{
    const int axes[4][2] = {{0,1},{1,0},{1,1},{1,-1}};
    if (!inside(row,col) || (winner != BLACK && winner != WHITE) ||
        board[row][col] != winner) return 0;
    for (int i=0; i<4; ++i) {
        int count=1;
        for (int sign=-1; sign<=1; sign+=2) {
            int dr=sign*axes[i][0], dc=sign*axes[i][1];
            int r=row+dr, c=col+dc;
            while (inside(r,c) && board[r][c]==winner) {
                ++count; r+=dr; c+=dc;
            }
        }
        if (count>=5) return 1;
    }
    return 0;
}
void uiBoard(int row, int col, int lastRow, int lastCol, int winner)
{
    printf("    ");
    for (int c=0; c<BOARD_SIZE; ++c) printf(" %2d ", c+1);
    endLine();
    for (int r=0; r<BOARD_SIZE; ++r) {
        printf("%2d  ", r+1);
        for (int c=0; c<BOARD_SIZE; ++c) {
            int cursor=r==row && c==col;
            int recent=r==lastRow && c==lastCol;
            int win=uiWinningCell(r,c,winner);
            int stone=board[r][c];
            const char *symbol=stone==BLACK ? (unicodeStones ? "\xE2\x97\x8F" : "X") :
                               stone==WHITE ? (unicodeStones ? "\xE2\x97\x8B" : "O") : "+";
            if (win) style("\x1b[1;33m");
            else if (recent) style("\x1b[1;36m");
            if (cursor) style("\x1b[7m");
            /* Brackets: cursor; braces: winning stone; *: latest move. */
            printf("%c%s%c%c",cursor?'[':win?'{':' ',symbol,cursor?']':win?'}':' ',recent?'*':' ');
            style("\x1b[0m");
        }
        endLine();
    }
    uiLine("%s", unicodeStones ? "Filled: Black / Hollow: White" : "X: Black / O: White");
    uiLine("[ ] Cursor  |  * Last move  |  { } Win");
}
