#ifndef GOMOKU_INPUT_H
#define GOMOKU_INPUT_H
#define KEY_UP 72
#define KEY_DOWN 80
#define KEY_LEFT 75
#define KEY_RIGHT 77
#define KEY_ENTER 13
#define KEY_ESC 27
#define KEY_UNDO 'u'
#define KEY_SAVE 's'
int getInput(void);
void moveCursor(int key, int *row, int *col);
#endif
