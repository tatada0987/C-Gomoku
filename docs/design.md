# Program Design Document

## C-Gomoku

- Language: C
- Environment: Windows / Visual Studio Code / GCC
- Development stage: Step 5 — Win and Draw Detection
- Last updated: December 5, 2026

## 1. Program Overview

C-Gomoku is a keyboard-controlled console game for two local players. It uses a 15x15 integer board, modular source files, and a GameState structure. The current design supports alternating turns, valid placement, victory and draw detection, and final result display. Restart and advanced features remain planned.

## 2. Program Objectives

Implement an interactive board, safe keyboard and array handling, local two-player gameplay, directional search, reliable match termination, and repeatable automated tests. Maintain an extensible design for menus, undo, persistence, AI, and replay.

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
| FR-13 | Exit with ESC | 3 |
| FR-14 | Manage state using a structure | 4 |
| FR-15 | Detect horizontal victory | 5 |
| FR-16 | Detect vertical victory | 5 |
| FR-17 | Detect both diagonal victories | 5 |
| FR-18 | Detect a draw | 5 |
| FR-19 | Display winner or draw and final board | 5 |
| FR-20 | Provide main menu | Planned: 6 |
| FR-21 | Restart a match | Planned: 6 |
| FR-22 | Undo moves | Planned: 7 |
| FR-23 | Save and load data | Planned: 8 |
| FR-24 | Computer opponent | Planned: 9 |
| FR-25 | AI difficulties | Planned: 9 |
| FR-26 | Match history | Planned: 10 |
| FR-27 | Replay | Planned: 10 |
| FR-28 | Reject moves after match completion | 5 |
| FR-29 | Prioritize victory over draw | 5 |
| FR-30 | Independent automated logic tests | 5 |

Stage numbers indicate the design and supplied implementation, not a guarantee of local test success.

## 4. Game Rules

The game uses freestyle rules. Black moves first; players alternate only after valid placement. Five or more consecutive stones along any of four axes win. An occupied or out-of-bounds position is invalid. A full board without a winner is a draw. After a result, no further moves are permitted. The current version waits for ESC; asking whether to play again is a Step 6 requirement.

## 5. System Architecture

```text
User -> main.c -> input.c
           |       |
           |       +-> board.h (size constant)
           +-> board.c
           +-> game.c -> board.c

test_game.c -> game.c + board.c
```

| Module | Responsibility |
|---|---|
| Main | Display, game loop, keyboard dispatch, result screen |
| Board | Data, initialization, rendering, placement validation |
| Input | Windows key decoding and bounded cursor movement |
| Game | State, turn management, placement orchestration, result evaluation |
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

Functions receive GameState pointers and use the arrow operator to update the original state.

### State Invariants

- moveCount equals the number of occupied cells in normal gameplay.
- An invalid placement does not change the board, turn, or count.
- A winning match has gameOver=1, winner=BLACK or WHITE, and isDraw=0.
- A drawn match has gameOver=1, winner=EMPTY, and isDraw=1.
- A result does not terminate program execution until ESC is pressed.
- Future undo/load operations must restore these invariants.

## 8. Board Module Design

Related files: include/board.h, src/board.c.

| Function | Return | Contract |
|---|---|---|
| initBoard(void) | void | Set every cell to EMPTY using nested loops |
| printBoard(int cursorRow, int cursorCol) | void | Render coordinates, stones and highlighted cursor |
| placeStone(int row, int col, int player) | int | Return 1 for successful placement, 0 for invalid input |

Placement checks row and column boundaries, empty cell status, and valid stone type before updating the array. All cells occupy three characters in the console. The symbols +, X, O indicate empty, black and white positions; brackets highlight the cursor.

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

`getInput()` reads `_getch()` from `conio.h`. If the first value is 0 or 224, it reads a second value and recognizes only supported arrow keys. Otherwise it accepts Enter or ESC and returns -1 for unsupported inputs.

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

`countDirection()` is intended to be called with valid coordinates, player and unit direction vectors by checkWin(). A zero direction returns 0.

### Initialization

Call initBoard(); set cursor to center, currentPlayer to BLACK, moveCount to zero, running to one, gameOver and isDraw to zero, and winner to EMPTY.

### Move Processing

```text
IF gameOver OR NOT running: RETURN 0
IF placeStone fails: RETURN 0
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

## 11. Main Module Design

Related file: src/main.c.

```text
Initialize GameState
WHILE running:
    Clear and redraw interface
    IF gameOver:
        Display final board, winner or draw, and total moves
        Read input; set running=0 if ESC
        Continue to next iteration
    Display current player and controls
    Read input
    Arrow key: moveCursor()
    Enter: playMove(); display status message
    ESC: set running=0
    Other key: no action
END WHILE
Display termination message
```

The result screen bypasses normal input handling, while playMove() independently rejects terminal-state moves. These two checks protect both the interface and underlying game logic.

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
| ESC | End program loop |

## 13. Console Interface Design

During gameplay, display title, mode, current player, board, cursor, move count, controls and status message. After completion, display Game Status: Finished, the final board, GAME OVER, Winner: Player 1 (BLACK) / Player 2 (WHITE) or Result: DRAW!, Total Moves, and Press ESC to exit. The screen is currently refreshed with system("cls"), which may flicker.

## 14. Build Design

```powershell
gcc src/main.c src/board.c src/input.c src/game.c -Iinclude -Wall -Wextra -o gomoku.exe
if ($LASTEXITCODE -eq 0) { .\gomoku.exe }
```

-Iinclude identifies the header directory; -Wall and -Wextra enable compiler warnings; -o selects the executable. The conditional run protects against outdated executables.

The separate test executable avoids linking the application main() and Windows input module:

```powershell
gcc tests/test_game.c src/board.c src/game.c -Iinclude -Wall -Wextra -o test_game.exe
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
| TC-16 | ESC | Program exits |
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

The supplied test_game.c uses assert() and deterministic board fixtures. The full-board draw fixture alternates colors using `(row + col/2) % 2`, checks all cells for absence of a winning line, removes the final black stone, and places it through playMove(). A separate synthetic fixture tests victory priority on the last cell; it is not a complete replay of a legal game. The reference test suite passed in a reconstructed Linux GCC build; interactive Windows tests remain for the developer.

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

- **Step 6:** Add a main menu and rematch prompt; reuse initGame() to reset board and state.
- **Undo:** Store row, column, player and needed prior state in a stack; update count and turn when undoing.
- **Save/load:** Serialize board, state and move history; validate loaded values and maintain invariants.
- **AI:** Random valid moves, heuristic attack/defense evaluation, then optional Minimax with Alpha-Beta Pruning.
- **History/replay:** Store completed matches and chronological moves.
- **UI:** Reduce flicker and improve display without changing core game rules.

## 18. Current Implementation Status

Steps 1–4 are reported complete. Step 5 code and reference logic tests have been prepared. Local build, interactive result screens, and repository integration require confirmation. The instructor's restart requirement is still pending Step 6.

## 19. Conclusion

The design separates board storage, input, match logic, and presentation. Bidirectional last-move search provides a compact and efficient victory algorithm, and explicit result flags allow safe termination and future restart support. The next stage will implement the menu and rematch workflow.
