#ifndef GOMOKU_UI_H
#define GOMOKU_UI_H
void uiInit(void);
void uiShutdown(void);
void uiClear(void);
void uiFrame(void);
void uiFinish(void);
void uiLine(const char *format, ...);
void uiTitle(const char *title);
void uiOption(const char *label, int selected);
/* Coordinates are zero-based; -1 disables a marker. */
void uiBoard(int row, int col, int lastRow, int lastCol, int winner);
int uiWinningCell(int row, int col, int winner);
#endif
