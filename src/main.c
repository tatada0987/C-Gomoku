#include <stdio.h>
#include <stdlib.h>
#include <direct.h>
#include "board.h"
#include "input.h"
#include "game.h"
#include "menu.h"
#include "save.h"
#include "records.h"
#include "ui.h"
static void displayGame(const GameState *game, const char *message)
{
    Move last;
    int lr = -1, lc = -1;
    if (peekMove(&game->history, &last)) { lr=last.row; lc=last.col; }
    uiFrame();
    uiTitle("G O M O K U  |  FIVE IN A ROW");
    uiLine("Mode: Two Player");
    if (game->gameOver) uiLine("Game Status: Finished");
    else uiLine("Current Turn: %s", getPlayerName(game->currentPlayer));
    uiBoard(game->cursorRow, game->cursorCol, lr, lc, game->winner);
    uiLine("Cursor: (%d, %d)  |  Move Count: %d", game->cursorRow+1, game->cursorCol+1, game->moveCount);
    if (!game->gameOver) {
        uiLine("Arrows: Move | Enter: Place | U: Undo | S: Save | ESC: Menu");
        uiLine("%s", message);
    }
    uiFinish();
}
static void playGame(int load)
{
    GameState game = {0};
    const char *message = "Place a stone.";
    if (load) {
        if (!loadGame(&game, SAVE_PATH)) {
            uiClear();
            printf("Cannot load game: file missing, invalid or unreadable.\nPress Enter or ESC.\n");
            for (;;) { int key = getInput(); if (key == KEY_ENTER || key == KEY_ESC) return; }
        }
        message = "Saved game loaded.";
    } else initGame(&game);
    while (game.running) {
        displayGame(&game, message);
        if (game.gameOver) {
            printf("\n========== GAME OVER ==========\n");
            if (game.isDraw) printf("Result: DRAW!\n");
            else printf("Winner: %s\n", getPlayerName(game.winner));
            printf("Total Moves: %d\n", game.moveCount);
            /* This branch runs once per completed match. */
            printf("%s\n", appendRecord(&game, RECORDS_PATH) ?
                   "Match recorded." : "Could not record match.");
            if (askRestart()) { initGame(&game); message = "New game started!"; continue; }
            return;
        }
        int key = getInput();
        switch (key) {
            case KEY_UP: case KEY_DOWN: case KEY_LEFT: case KEY_RIGHT:
                moveCursor(key, &game.cursorRow, &game.cursorCol); message = "Place a stone."; break;
            case KEY_ENTER:
                message = playMove(&game) ? "Stone placed successfully." : "Invalid move!"; break;
            case KEY_UNDO:
                message = undoMove(&game) ? "Last move undone." : "No move to undo!"; break;
            case KEY_SAVE:
                message = saveGame(&game, SAVE_PATH) ? "Game saved." : "Save failed."; break;
            case KEY_ESC: game.running = 0; break;
        }
    }
}
int main(void)
{
    uiInit();
    uiClear();
    _mkdir("data"); /* Existing directory is harmless; I/O functions report failures. */
    for (;;) {
        switch (showMainMenu()) {
            case MENU_TWO_PLAYER: playGame(0); break;
            case MENU_LOAD: playGame(1); break;
            case MENU_RECORDS: showRecords(); break;
            case MENU_RULES: showRules(); break;
            case MENU_EXIT: uiClear(); uiLine("Thank you for playing!"); uiShutdown(); return 0;
        }
    }
}
