#ifndef INPUT_H
#define INPUT_H

#define KEY_UP 72
#define KEY_DOWN 80
#define KEY_LEFT 75
#define KEY_RIGHT 77

#define KEY_ENTER 13
#define KEY_ESC 27

#define KEY_UNDO 117

int getInput(void);

void moveCursor(int key, int *row, int *col);

#endif