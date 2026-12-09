# Program Design Document

## C-Gomoku

- Language: C
- Environment: Windows / Visual Studio Code / GCC
- Development stage: Step 11 — Console UI Improvement
- Last updated: December 9, 2026

## 1. Program Overview

C-Gomoku is a keyboard-controlled console game for two local players. It uses a 15x15 integer board, modular source files, and a GameState structure. The current design supports alternating turns, valid placement, victory and draw detection, and final result display. The Step 6 design adds a main menu, rules screen and restart prompt. Step 7 introduces a bounded move-history stack and active-match undo. Steps 8 and 10 add validated persistence and completed-match replay. Step 9 (AI) is excluded.

## 2. Program Objectives

Implement an interactive board, safe keyboard and array handling, local two-player gameplay, directional search, reliable match termination, and repeatable automated tests. Maintain an extensible design for menus, undo, persistence, and replay.

## 3. Functional Requirements

| ID | Requirement | Stage |
|---|---|---|
| FR-01 | Initialize 15x15 board | 2 |
| FR-02 | Display board | 2 |
| FR-03 | Display coordinates | 2 |
| FR-04 | Process keyboard input | 3 |
| FR-05 | Move cursor using arrow keys | 3 |
| FR-06 | Restrict cursor to board | 3 |
| FR-07 | Place stones with Enter | 3 |
| FR-08 | Reject occupied positions | 3 |
| FR-09 | Count successful moves | 3 |
| FR-10 | Display current player | 4 |
| FR-11 | Alternate black and white turns | 4 |
| FR-12 | Preserve turn after invalid move | 4 |
| FR-13 | ESC navigation and application exit from menu | 6 |
| FR-14 | Manage state using a structure | 4 |
| FR-15 | Detect horizontal victory | 5 |
| FR-16 | Detect vertical victory | 5 |
| FR-17 | Detect both diagonal victories | 5 |
| FR-18 | Detect a draw | 5 |
| FR-19 | Display winner or draw and final board | 5 |
| FR-20 | Provide main menu | 6 |
| FR-21 | Restart a match | 6 |
| FR-22 | Undo moves | 7 |
| FR-23 | Save and load data | 8 |
| FR-24 | Computer opponent | Excluded: 9 |
| FR-25 | AI difficulties | Excluded: 9 |
| FR-26 | Match history | 10 |
| FR-27 | Replay | 10 |
| FR-28 | Reject moves after match completion | 5 |
| FR-29 | Prioritize victory over draw | 5 |
| FR-30 | Independent automated logic tests | 5 |
| FR-31 | Display rules and return to menu | 6 |
| FR-32 | Ask whether to play again after win or draw | 6 |
| FR-33 | Return to menu without saving an abandoned match | 6 |
| FR-34 | Highlight cursor, latest move and winning stones | 11 |
| FR-35 | Reduce gameplay redraw flicker with a fallback | 11 |

Stage numbers indicate the design and supplied implementation, not a guarantee of local test success.

## 4. Game Rules

The game uses freestyle rules. Black moves first; players alternate only after valid placement. Five or more consecutive stones along any of four axes win. An occupied or out-of-bounds position is invalid. A full board without a winner is a draw. During active play, U or u undoes the latest move. After a result, neither further placement nor undo is permitted. After a result, YES starts a fresh match, while NO or ESC returns to the main menu.

## 5. System Architecture

```text
User -> main.c -> menu.c -> input.c
           +-----> input.c
           |       |
           |       +-> board.h (size constant)
           +-> board.c
           +-> game.c -> board.c + history.c

test_game.c / test_history.c -> game.c + board.c + history.c
```

| Module | Responsibility |
|---|---|
| Main | Application loop, match loop, keyboard dispatch, result screen |
| Menu | MenuOption selection, rules screen and rematch prompt |
| Board | Data, initialization, rendering, placement validation |
| Input | Windows key decoding and bounded cursor movement |
| Game | State, turn management, placement orchestration, result evaluation |
| History | Fixed-capacity LIFO stack of Move records |
| Save | Snapshot serialization and restoration |
| Records | Completed-match storage, statistics and replay |
| UI | Console rendering, terminal mode management, markers |
| Test | Noninteractive assertions using board and game modules |

Separating game logic from input allows automated testing without the Windows-specific console dependency. Headers declare the interfaces; source files define the functions.

## 6. Board Data Structure

```c
#define BOARD_SIZE 15
#define EMPTY 0
#define BLACK 1
#define WHITE 2
extern int board[BOARD_SIZE][BOARD_SIZE];
```

The board is defined once in board.c and declared with extern in board.h. There are 225 cells. Internal indices are 0–14, while displayed coordinates are 1–15. The initial cursor is (7,7) internally and (8,8) on screen.

## 7. Game State Structure

```c
typedef struct
{
    int cursorRow;
    int cursorCol;
    int currentPlayer;
    int moveCount;
    int running;
    int gameOver;
    int winner;
    int isDraw;
    MoveHistory history;
} GameState;
```

| Member | Type | Initial value | Purpose |
|---|---|---|---|
| cursorRow | int | 7 | Cursor row |
| cursorCol | int | 7 | Cursor column |
| currentPlayer | int | BLACK | Player to move; last mover after terminal result |
| moveCount | int | 0 | Occupied cells / successful moves |
| running | int | 1 | Program execution flag |
| gameOver | int | 0 | Match completion flag |
| winner | int | EMPTY | Winning stone type |
| isDraw | int | 0 | Draw flag |
| history | MoveHistory | top = -1 | Chronological move records |

Functions receive GameState pointers and use the arrow operator to update the original state.

### State Invariants

- moveCount equals the number of occupied cells in normal gameplay.
- An invalid placement does not change the board, turn, or count.
- A winning match has gameOver=1, winner=BLACK or WHITE, and isDraw=0.
- A drawn match has gameOver=1, winner=EMPTY, and isDraw=1.
- A result does not terminate the application. YES resets the match, while NO or ESC returns to the main menu.
- In normal gameplay, history.top + 1 equals moveCount and the occupied cell count. Undo maintains all invariants; loading restores them by replaying validated moves.

## 8. Board Module Design

Related files: include/board.h, src/board.c.

| Function | Return | Contract |
|---|---|---|
| initBoard(void) | void | Set every cell to EMPTY using nested loops |
| printBoard(int cursorRow, int cursorCol) | void | Render coordinates, stones and highlighted cursor |
| placeStone(int row, int col, int player) | int | Return 1 for successful placement, 0 for invalid input |

Placement checks row and column boundaries, empty cell status, and valid stone type before updating the array. The original board renderer uses three characters per cell; Step 11 adds a separate four-column presentation renderer. The symbols +, X, O indicate empty, black and white positions; brackets highlight the cursor.

## 9. Input Module Design

Related files: include/input.h, src/input.c.

| Constant | Code |
|---|---|
| KEY_UP | 72 |
| KEY_DOWN | 80 |
| KEY_LEFT | 75 |
| KEY_RIGHT | 77 |
| KEY_ENTER | 13 |
| KEY_ESC | 27 |
| KEY_UNDO | 117 (u) |

`getInput()` reads `_getch()` from `conio.h`. If the first value is 0 or 224, it reads a second value and recognizes only supported arrow keys. Otherwise it accepts Enter or ESC, normalizes U/u to KEY_UNDO, and returns -1 for unsupported inputs.

`moveCursor(int key, int *row, int *col)` changes row or column by one, checking the corresponding boundary before modifying the value. This design prevents out-of-range movement and allows the function to update the caller's coordinates.

## 10. Game Module Design

Related files: include/game.h, src/game.c.

| Function | Return | Contract |
|---|---|---|
| initGame(GameState *game) | void | Reset board, cursor, player, count and result flags |
| changeTurn(GameState *game) | void | Alternate BLACK and WHITE |
| playMove(GameState *game) | int | Validate and evaluate move; return 1 on success |
| getPlayerName(int player) | const char * | Return display name or unknown-player string |
| countDirection(int row, int col, int dRow, int dCol, int player) | int | Count contiguous matching neighbors along one nonzero unit direction |
| checkWin(int row, int col, int player) | int | Return 1 if last stone belongs to a winning line |
| checkDraw(const GameState *game) | int | Return 1 when moveCount is 225 and winner is EMPTY |
| undoMove(GameState *game) | int | Undo the latest active-match move, or return 0 without modifying state |

`countDirection()` is intended to be called with valid coordinates, player and unit direction vectors by checkWin(). A zero direction returns 0.

### Initialization

Call initBoard(); set cursor to center, currentPlayer to BLACK, moveCount to zero, running to one, gameOver and isDraw to zero, and winner to EMPTY; call initHistory(&game->history).

### Move Processing

```text
IF gameOver OR NOT running: RETURN 0
IF history is full: RETURN 0
IF placeStone fails: RETURN 0
Push move record; if push fails, clear the newly placed cell and return 0
Increment moveCount
IF checkWin(last row, last col, currentPlayer):
    winner = currentPlayer
    gameOver = 1
    RETURN 1
IF checkDraw(game):
    isDraw = 1
    gameOver = 1
    RETURN 1
changeTurn(game)
RETURN 1
```

The current player is not switched after a terminal move. This ensures the recorded winner corresponds to the stone just placed.

## 11. Main and Menu Module Design

Related files: src/main.c, src/menu.c, include/menu.h.

| Function | Contract |
|---|---|
| main() | Dispatch menu actions repeatedly until exit |
| playGame(int load) | Start or restore a local match; repeat after YES; return after NO or ESC |
| displayGame(const GameState *game, const char *message) | Render board and state without changing state |
| showMainMenu(void) | Return selected MenuOption |
| showRules(void) | Display rules until Enter or ESC |
| askRestart(void) | Return 1 for YES; 0 for NO or ESC |

```c
typedef enum
{
    MENU_EXIT = 0,
    MENU_TWO_PLAYER,
    MENU_RULES,
    MENU_LOAD,
    MENU_RECORDS
} MenuOption;
```

Menu labels and action values are stored in parallel arrays. The initial selection is zero. Up uses `(selected + optionCount - 1) % optionCount`; Down uses `(selected + 1) % optionCount`. Enter returns the associated action, ESC returns MENU_EXIT, and unsupported input is ignored. The rematch selection starts at YES and toggles with `1 - selected`. Carriage return and fflush(stdout) update the selection line without clearing the final board.

```text
APPLICATION LOOP:
    Read menu selection
    IF Exit: terminate application
    IF Rules: display rules and return to menu
    IF Match History: browse and replay records
    IF Two Player or Load Game:
        Initialize or restore game; reject invalid saves
        WHILE running:
            Display game
            IF gameOver:
                Display result and append completed match once
                IF askRestart():
                    Initialize game and reset message
                    Continue match loop
                ELSE: return to menu
            Read input
            Arrow: move cursor
            Enter: process move and update message
            U/u: undo move and update message
            S/s: save active match
            ESC: end match loop
        Return to menu
```

The application loop is independent of match completion. The match loop uses existing gameOver and running flags; no recursive restart is needed. The board and GameState are reset together by initGame(). Display functions are static to main.c and accept const state pointers. The game logic remains unchanged from Step 5, including rejection of terminal-state moves. Abandoned matches are not recorded; a manual save remains available. Menu functions depend only on the input module and standard console functions.

## 12. Error Handling and Validation

| Condition | Handling |
|---|---|
| Cursor boundary | Prevent movement |
| Invalid keyboard input | Ignore |
| Occupied / invalid position | Return failure without state changes |
| Invalid player value | Reject placement or victory check |
| Invalid checkWin coordinate | Return 0 before array access |
| Different color or empty cell | Stop directional search |
| Search reaches edge | Stop before out-of-bounds access |
| Match finished | Reject further moves |
| Full board and winning final move | Store winner instead of draw |
| ESC during match | End match loop and return to menu |
| ESC at main menu | End application loop |

## 13. Console Interface Design

During gameplay, display title, mode, current player, board, cursor, move count, controls and status message. After completion, display Game Status: Finished, the final board, GAME OVER, Winner: Player 1 (BLACK) / Player 2 (WHITE) or Result: DRAW!, Total Moves, and a YES/NO rematch prompt. The screen is currently refreshed with system("cls"), which may flicker.

## 14. Build Design

```powershell
gcc src/main.c src/board.c src/input.c src/game.c src/menu.c src/history.c src/save.c src/records.c src/ui.c -Iinclude -Wall -Wextra -o gomoku.exe
if ($LASTEXITCODE -eq 0) { .\gomoku.exe }
```

-Iinclude identifies the header directory; -Wall and -Wextra enable compiler warnings; -o selects the executable. The conditional run protects against outdated executables.

The separate test executable avoids linking the application main() and Windows input module:

```powershell
gcc tests/test_game.c src/board.c src/game.c src/history.c -Iinclude -Wall -Wextra -o test_game.exe
if ($LASTEXITCODE -eq 0) { .\test_game.exe }
```

## 15. Testing Design

| ID | Case | Expected outcome |
|---|---|---|
| TC-01 | Board initialization | All 225 cells empty |
| TC-02 | State initialization | Correct initial flags and values |
| TC-03 | Cursor start | Displayed (8,8) |
| TC-04 | Arrow keys | Correct cursor movement |
| TC-05 | Boundaries | Cursor remains inside board |
| TC-06 | First turn | Black |
| TC-07 | Valid black placement | Black stone placed |
| TC-08 | Black turn completed | White turn |
| TC-09 | Valid white placement | White stone placed |
| TC-10 | White turn completed | Black turn |
| TC-11 | Duplicate placement | Rejected |
| TC-12 | Invalid move | Turn unchanged |
| TC-13 | Invalid move | Count unchanged |
| TC-14 | Valid move | Count increases by one |
| TC-15 | Invalid keyboard input | No unintended action |
| TC-16 | ESC during match | Return to main menu |
| TC-17 | Horizontal five | Victory |
| TC-18 | Vertical five | Victory |
| TC-19 | Main diagonal five | Victory |
| TC-20 | Anti-diagonal five | Victory |
| TC-21 | Both player colors | Correct victory detection |
| TC-22 | Four stones | No victory |
| TC-23 | Six stones | Victory |
| TC-24 | Gap filled in middle | Victory |
| TC-25 | Edge / corner | Correct safe search |
| TC-26 | Opponent interrupts line | No false victory |
| TC-27 | Invalid checkWin inputs | Return 0 |
| TC-28 | Full board without winner | Draw |
| TC-29 | Winning final move | Victory, not draw |
| TC-30 | Post-game placement | Rejected |
| TC-31 | Reinitialize after match | Board and flags reset |
| TC-32 | Final result display | Correct winner or draw and count |
| TC-33 | Menu wrap in both directions | Selection cycles through all three options |
| TC-34 | Rules Enter/ESC | Return to main menu |
| TC-35 | Rematch YES | Reset all board and state data |
| TC-36 | Rematch NO/ESC | Return to main menu |
| TC-37 | Menu Exit/ESC | Terminate application |
| TC-38 | Repeated restart | No stale state or recursive calls |
| TC-39 | Invalid menu key | No selection change |

The supplied test_game.c uses assert() and deterministic board fixtures. The full-board draw fixture alternates colors using `(row + col/2) % 2`, checks all cells for absence of a winning line, removes the final black stone, and places it through playMove(). A separate synthetic fixture tests victory priority on the last cell; it is not a complete replay of a legal game. The reference test suite passed in a reconstructed Linux GCC build; interactive Windows tests remain for the developer.


### Build and Run Stack and Undo Tests

```powershell
gcc tests/test_history.c src/board.c src/game.c src/history.c -Iinclude -Wall -Wextra -o test_history.exe
if ($LASTEXITCODE -eq 0) { .\test_history.exe }
```

Expected: `All history and undo tests passed.`

## 16. Victory and Draw Detection Algorithm

### Directional Search

| Axis | Row offset | Column offset |
|---|---|---|
| Horizontal | 0 | 1 |
| Vertical | 1 | 0 |
| Main diagonal | 1 | 1 |
| Anti-diagonal | 1 | -1 |

Starting from the last stone, examine adjacent cells in the positive and negative directions. Count only contiguous matching stones and stop at a boundary or mismatch. The total is 1 + positive count + negative count. A total of at least WIN_COUNT (5) returns success.

```text
FOR each direction (dr, dc):
    total = 1
    total += countDirection(row, col, dr, dc, player)
    total += countDirection(row, col, -dr, -dc, player)
    IF total >= 5: RETURN 1
RETURN 0
```

The last move is sufficient because a new winning line must contain the newly placed stone, provided the preceding state did not already contain a win and the game stops immediately after victory.

### Complexity

For a board with side length N, checking four axes requires O(N) worst-case time and O(1) auxiliary space. Scanning the entire board would inspect O(N^2) cells even before any directional checks. The draw test is O(1), using the maintained move count. Board initialization and rendering are O(N^2).

### Draw and Result Priority

After every successful placement, check victory first. If no win exists and moveCount equals N*N, mark a draw. Switch turns only if neither terminal condition is true.

## 17. Future System Design

- **Undo:** Implemented as described in Section 20; redo and post-result undo are outside the current scope.
- **Save/load:** Implemented as described in Section 21.
- **AI:** Excluded by the developer; no AI modes or difficulties are required.
- **History/replay:** Implemented as described in Section 22.
- **UI:** Step 11 supplies cursor-home redraw and styled markers; local verification is pending.

## 18. Current Implementation Status

Steps 1–4 are reported complete. The developer requested advancement after Step 5, but detailed local test results are not recorded. Steps 6–8 and 10 code are supplied and are pending local Windows verification and repository integration. Step 9 is skipped. The design covers the instructor’s core game and restart requirements once verified.

## 19. Conclusion

The design separates board storage, input, match logic, and presentation. Bidirectional last-move search provides a compact and efficient victory algorithm, and explicit result flags allow safe termination and future restart support. The menu and rematch design reuses existing initialization and game logic. The move-history stack extends this architecture and prepares the project for save/load and replay.

## 20. Move History and Undo Design

Related files: include/history.h and src/history.c.

```c
#define MAX_MOVES (BOARD_SIZE * BOARD_SIZE)
typedef struct { int row, col, player; } Move;
typedef struct { Move moves[MAX_MOVES]; int top; } MoveHistory;
```

| Function | Contract |
|---|---|
| initHistory | Set top to -1 |
| isHistoryEmpty / isHistoryFull | Check stack bounds |
| pushMove | Append a record or return 0 if full |
| popMove | Copy latest record to output and decrement top, or return 0 if empty |
| peekMove | Copy latest record without changing top, or return 0 if empty |

Undo algorithm: reject if gameOver, not running, count is zero, or history size differs from moveCount. Peek and validate coordinates, player and matching board cell. Pop the record, clear the cell, decrement moveCount, restore currentPlayer to the removed stone's player, and restore the cursor to its position. No result flags need changing because undo is restricted to active matches. Invalid placement never pushes a record. Restart resets top to -1. The board and history remain synchronized during normal play. Existing synthetic draw fixtures bypass ordinary history construction and are used only to test result detection, not undo.

Push, pop, peek and undo are O(1); the stack reserves O(N^2) storage. The new tests exercise overflow, underflow, LIFO order, peek, valid and invalid placement, repeated undo, reset, and post-result rejection. Interactive U/u and menu behavior require Windows testing.


## 21. Save and Load Design

`save.h` defines Snapshot: row, col, count, result and moves[MAX_MOVES]. Result is -1 for active play, 0 for draw, 1 for black win and 2 for white win. The format uses zero-based coordinates:

```text
GOMOKU1
7 8 2 -1
7 7 1
7 8 2
END
```

The board and next player are derived rather than duplicated. `captureSnapshot()` copies the valid history; `writeSnapshot()` writes text; `readSnapshot()` parses bounded integers and validates format; `restoreSnapshot()` initializes temporary state and applies the moves using `playMove()`. It rejects wrong turns, occupied positions, out-of-range coordinates, moves after completion and result mismatches. Since board storage is global, it backs up the array and restores it on validation-only requests or failures. The game structure is assigned only after full validation. `saveGame()` writes a temporary file then replaces the single save slot; `loadGame()` accepts active snapshots only and rejects trailing data. Saving and restoring require O(N² + MN) worst-case time where M is the number of moves and N is board width, because each replayed move can search four axes. Auxiliary storage is O(N²).

## 22. Match Records and Replay Design

`records.h` defines MatchRecord (local date/time and Snapshot) and MatchStats (total, black, white, draws). Each append starts with `MATCH1 YYYY-MM-DDTHH:MM:SS` followed by a GOMOKU1 snapshot. `appendRecord()` rejects active or invalid matches. It runs once per completed match before the rematch prompt. `readRecords()` streams and validates every match, accumulates statistics and optionally returns a selected record. Replay initializes an empty board, displays the first K moves, and increments or decrements K with arrow keys. It restores the prior global board on exit. Replay never updates statistics. The screen supports one record at a time, Up/Down selection, Enter to replay and ESC to leave. Statistics count colors rather than named players. Appending is not transactional; a truncated record is detected on subsequent reads, and manual recovery may be necessary. The implementation assumes a single process.

## 23. Persistence Test Design

| Case | Expected result |
|---|---|
| Missing save | Failure, no state change |
| Save and overwrite | Latest active snapshot saved |
| Restore | Board, player, cursor and count restored |
| Undo after restore | Correct latest stone removed |
| Duplicate position in file | Rejected, existing state unchanged |
| Missing record file | Zero statistics |
| Active match record | Rejected |
| Completed matches | Correct count, result and move history |
| Save completed match | Rejected |
| Replay controls | Navigate from zero moves to final position and return |

### Save and Match Record Tests

```powershell
gcc tests/test_save.c src/board.c src/game.c src/history.c src/save.c src/records.c src/input.c src/ui.c -Iinclude -Wall -Wextra -o test_save.exe
if ($LASTEXITCODE -eq 0) { .\test_save.exe }
```

Expected: `All save and record tests passed.` The new persistence test passed on Linux GCC with AddressSanitizer and UndefinedBehaviorSanitizer against reconstructed Step 7 logic and a noninteractive input stub. Windows input, Windows file replacement and the developer's working copy remain unverified.

## Step 11. Console Presentation Design

The UI module is called by main, menu and records. It reads the global board without modifying game state. `uiInit()` enables virtual terminal processing and UTF-8 on Windows if supported; `uiShutdown()` restores the original console mode and code page on normal exit. `uiFrame()` uses cursor-home redraw for a sufficiently large terminal (72 x 36); `uiLine()` erases residual text and `uiFinish()` clears remaining lines. Otherwise the Windows console uses full clearing. `uiBoard()` uses the cursor coordinates and latest retained stack entry; replay provides its own latest move. `uiWinningCell()` checks the four axes in both directions and returns true for a winner-colored stone belonging to a line of at least five. It is presentation-only and does not decide match outcomes. Worst-case winning highlight rendering costs O(N^3) for an N x N board; ordinary board rendering is O(N^2). The new rendering module does not alter persistence, undo, or victory rules. ASCII fallback avoids Unicode alignment issues. Cursor markers override braces when overlapping; colors remain available on VT terminals.

Verification: reference Linux syntax checks with reconstructed headers and independent winning-cell assertions passed. Actual Windows mode setup, glyph alignment, redraw, menu, replay, save and undo regression checks remain pending.
