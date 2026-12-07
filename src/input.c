#include <conio.h>
#include "input.h"
#include "board.h"

// Read keyboard input
int getInput(void)
{
    int key = _getch();

    // Handle extended keys
    if (key == 0 || key == 224)
    {
        key = _getch();

        switch (key)
        {
            case KEY_UP:
            case KEY_DOWN:
            case KEY_LEFT:
            case KEY_RIGHT:

                return key;

            default:

                return -1;
        }
    }

    if (key == KEY_ENTER || key == KEY_ESC)
    {
        return key;
    }

    // Handle uppercase and lowercase U
    if (key == 'u' || key == 'U')
    {
        return KEY_UNDO;
    }

    return -1;
}

// Move the cursor within the board
void moveCursor(int key, int *row, int *col)
{
    switch (key)
    {
        case KEY_UP:

            if (*row > 0)
                (*row)--;

            break;

        case KEY_DOWN:

            if (*row < BOARD_SIZE - 1)
                (*row)++;

            break;

        case KEY_LEFT:

            if (*col > 0)
                (*col)--;

            break;

        case KEY_RIGHT:

            if (*col < BOARD_SIZE - 1)
                (*col)++;

            break;
    }
}