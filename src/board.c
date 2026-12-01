#include <stdio.h>
#include "board.h"

// 오목판 배열 정의
int board[BOARD_SIZE][BOARD_SIZE];

// 오목판 초기화
void initBoard(void)
{
    for (int row = 0; row < BOARD_SIZE; row++)
    {
        for (int col = 0; col < BOARD_SIZE; col++)
        {
            board[row][col] = EMPTY;
        }
    }
}

// 오목판 출력
void printBoard(void)
{
    printf("\n");
    printf("   ");

    // 열 번호 출력
    for (int col = 0; col < BOARD_SIZE; col++)
    {
        printf("%2d ", col + 1);
    }

    printf("\n");

    // 오목판 출력
    for (int row = 0; row < BOARD_SIZE; row++)
    {
        // 행 번호 출력
        printf("%2d ", row + 1);

        for (int col = 0; col < BOARD_SIZE; col++)
        {
            if (board[row][col] == EMPTY)
            {
                printf(" + ");
            }
            else if (board[row][col] == BLACK)
            {
                printf(" X ");
            }
            else if (board[row][col] == WHITE)
            {
                printf(" O ");
            }
        }

        printf("\n");
    }

    printf("\n");
    printf("X : Black Stone\n");
    printf("O : White Stone\n");
}