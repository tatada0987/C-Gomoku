#include <stdio.h>
#include "board.h"

int main(void)
{
    printf("========================\n");
    printf("         GOMOKU         \n");
    printf("========================\n");

    // 오목판 초기화
    initBoard();


    // 오목판 출력
    printBoard();

    return 0;
}