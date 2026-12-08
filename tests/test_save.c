#include <assert.h>
#include <stdio.h>
#include "save.h"
#include "records.h"
#include "board.h"
static void put(GameState *g, int r, int c) {
    g->cursorRow=r; g->cursorCol=c; assert(playMove(g));
}
int main(void)
{
    const char *save = "test_step8_save.tmp";
    const char *records = "test_step10_records.tmp";
    GameState g = {0}; MatchStats stats; MatchRecord rec;
    remove(save); remove(records);
    initGame(&g); assert(!loadGame(&g, save));
    put(&g,7,7); put(&g,7,8); put(&g,8,7);
    g.cursorRow=4; g.cursorCol=5;
    assert(saveGame(&g,save)); assert(saveGame(&g,save));
    initGame(&g); assert(loadGame(&g,save));
    assert(g.moveCount==3 && g.currentPlayer==WHITE && g.cursorRow==4 && g.cursorCol==5);
    assert(board[7][7]==BLACK && board[7][8]==WHITE && board[8][7]==BLACK);
    assert(undoMove(&g) && board[8][7]==EMPTY && g.currentPlayer==BLACK && g.moveCount==2);
    FILE *fp=fopen(save,"w"); assert(fp);
    fputs("GOMOKU1\n7 7 2 -1\n7 7 1\n7 7 2\nEND\n",fp); fclose(fp);
    assert(!loadGame(&g,save)); assert(g.moveCount==2 && board[7][8]==WHITE);
    assert(readRecords(records,&stats,-1,NULL) && stats.total==0);
    assert(!appendRecord(&g,records));
    initGame(&g);
    for(int c=0;c<4;++c){put(&g,0,c);put(&g,1,c);}
    put(&g,0,4); assert(g.gameOver && g.winner==BLACK);
    assert(appendRecord(&g,records)); assert(appendRecord(&g,records));
    assert(readRecords(records,&stats,1,&rec));
    assert(stats.total==2 && stats.black==2 && rec.game.count==9 && rec.game.result==BLACK);
    assert(board[0][4]==BLACK && g.moveCount==9);
    assert(!saveGame(&g,save));
    remove(save); remove(records);
    puts("All save and record tests passed."); return 0;
}
