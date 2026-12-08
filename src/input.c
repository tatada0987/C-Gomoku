#include <conio.h>
#include "input.h"
#include "board.h"
int getInput(void)
{
    int key = _getch();
    if (key == 0 || key == 224) {
        key = _getch();
        switch (key) {
            case KEY_UP: case KEY_DOWN: case KEY_LEFT: case KEY_RIGHT: return key;
            default: return -1;
        }
    }
    if (key == KEY_ENTER || key == KEY_ESC) return key;
    if (key == 'u' || key == 'U') return KEY_UNDO;
    if (key == 's' || key == 'S') return KEY_SAVE;
    return -1;
}
void moveCursor(int key, int *row, int *col)
{
    switch (key) {
        case KEY_UP: if (*row > 0) --*row; break;
        case KEY_DOWN: if (*row < BOARD_SIZE-1) ++*row; break;
        case KEY_LEFT: if (*col > 0) --*col; break;
        case KEY_RIGHT: if (*col < BOARD_SIZE-1) ++*col; break;
    }
}
