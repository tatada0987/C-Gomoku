# C-Gomoku

## Gomoku Game in C

## 1. Project Overview

C-Gomoku is a console-based freestyle Gomoku (Five in a Row) game written in C for the second-semester 2026 university C programming final project. Two local players share a keyboard and compete to connect at least five stones of the same color horizontally, vertically, or diagonally.

## 2. Project Motivation

I selected Gomoku because of my interest in game programming and because it provides a practical way to apply arrays, functions, pointers, structures, input validation, data structures, and algorithms. The project develops these concepts incrementally, with optional AI opponents, persistence, and match history planned after the core game is complete.

## 3. Project Objectives

- Improve C programming and problem-solving skills.
- Apply arrays, functions, pointers, structures, and modular programming.
- Implement keyboard input, turn management, and victory detection.
- Validate game rules with repeatable tests.
- Apply stacks and explore file I/O, and game-search algorithms in future stages.
- Maintain development records using Git and GitHub.

## 4. Game Rules

- The board contains 15 rows and 15 columns (225 positions).
- Black moves first; black and white alternate after successful moves.
- A stone may only be placed on an empty, valid position.
- Invalid moves do not change the turn or move count.
- Five or more consecutive stones of one color in any of the four axes win.
- A full board with no winner is a draw; victory takes precedence over a draw.
- No additional stones may be placed after the result is determined.
- The final board and result remain visible during the rematch prompt.
- Select YES to start a fresh match or NO/ESC to return to the main menu.

## 5. Features

### Core Features

- [x] 15x15 board, initialization, coordinates, and display
- [x] Keyboard input, cursor movement, and cursor highlighting
- [x] Boundary validation and stone placement
- [x] Duplicate move prevention and move counter
- [x] ESC navigation and application termination from the menu
- [x] Local two-player mode and turn management
- [x] Current player display and GameState structure
- [x] Four-axis victory detection (five or more stones)
- [x] Draw detection and victory priority
- [x] Winner and final result display
- [x] Post-game move prevention
- [x] Automated game logic test source
- [x] Main menu, rules screen and restart system (implementation supplied; local verification pending)

The Step 5 and Step 6 checkboxes describe the supplied implementation. Local Windows testing and the final commit must be confirmed by the developer.

### Additional Features

- [x] Undo system (implementation supplied; local verification pending)
- [ ] Save and load system
- [ ] Player vs AI mode
- [ ] Random move AI
- [ ] Heuristic evaluation AI
- [ ] Minimax and Alpha-Beta Pruning
- [ ] AI difficulty settings
- [ ] Match history and win/loss statistics
- [ ] Game replay
- [ ] Improved console interface

## 6. Development Environment

| Category | Technology |
|---|---|
| Language | C |
| IDE | Visual Studio Code |
| Compiler | GCC (MinGW-w64 / MSYS2 UCRT64) |
| OS | Windows |
| Version control | Git and GitHub |
| Application | Console application |

## 7. Technologies and Programming Concepts

**Currently used:** two-dimensional arrays, macro constants, nested loops, conditional and switch statements, functions, pointers, extern declarations, header files, structures, typedef, structure pointers, modular programming, real-time keyboard input, game loop, input validation, game state management, directional vectors, bidirectional linear search, early termination, assertion-based testing, enumerations, menu state, cyclic selection with modulo, and nested application/match loops, array-based LIFO stacks, push, pop, peek, and state restoration.

**Planned:** file I/O, recursion, random number generation, heuristic evaluation, Minimax, and Alpha-Beta Pruning.

## 8. Project Structure

```text
C-Gomoku/
├── src/
│   ├── main.c
│   ├── board.c
│   ├── input.c
│   ├── game.c
│   ├── menu.c
│   └── history.c
├── include/
│   ├── board.h
│   ├── input.h
│   ├── game.h
│   ├── menu.h
│   └── history.h
├── tests/
│   ├── test_game.c
│   └── test_history.c
├── docs/
│   ├── design.md
│   └── development-log.md
├── .gitignore
└── README.md
```

| Module / file | Responsibility |
|---|---|
| main.c | Application loop, match loop, interface, input dispatch and result display |
| menu.c / menu.h | Main menu, rules screen, rematch selection and MenuOption enum |
| board.c / board.h | Board data, rendering, placement validation, constants |
| input.c / input.h | Keyboard input, cursor movement, key constants |
| game.c / game.h | GameState, initialization, turns, victory, draw and move processing |
| history.c / history.h | Move records and bounded LIFO stack |
| tests/test_history.c | Stack and undo regression tests |
| tests/test_game.c | Independent assertion-based logic tests |
| docs/design.md | Program architecture and algorithm design |
| docs/development-log.md | Development history and troubleshooting |
| .gitignore | Excluded build artifacts and local data |
| README.md | Project overview and usage |

## 9. Program Architecture

```text
main.c ──> menu.c ──> input.c
   ├─────> input.c ──> board.h (board size)
   │
   ├─────> board.c (rendering)
   └─────> game.c ──> board.c (state and placement) + history.c

test_game.c / test_history.c ──> game.c + board.c + history.c
```

Each module has a corresponding header where appropriate. The game logic is independent of Windows keyboard input, allowing the test program to run without interactive console controls.

## 10. Data Structures

```c
#define BOARD_SIZE 15
int board[BOARD_SIZE][BOARD_SIZE];
```

| Value | Constant | Meaning |
|---|---|---|
| 0 | EMPTY | Empty position |
| 1 | BLACK | Black stone |
| 2 | WHITE | White stone |

Internal indices range from 0 to 14; displayed coordinates range from 1 to 15.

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

GameState separates program execution (`running`) from match completion (`gameOver`). The winner is EMPTY until a player wins, and isDraw is set only for a full board without a winner. Structure pointers allow functions to modify the original state.

The Move structure stores row, col and player. MoveHistory contains Move moves[MAX_MOVES] and int top. MAX_MOVES equals BOARD_SIZE * BOARD_SIZE (225). Empty stacks have top = -1.

## 11. Development Roadmap

### Phase 1 — Core Gameplay
- [x] Step 1. Project Planning and Environment Setup
- [x] Step 2. Gomoku Board Implementation
- [x] Step 3. Keyboard Input and Cursor Control
- [x] Step 4. Turn-Based Gameplay
- [x] Step 5. Win and Draw Detection (implementation supplied; local verification pending)
- [x] Step 6. Main Menu and Restart System (implementation supplied; local verification pending)

### Phase 2 — Advanced Features
- [x] Step 7. Undo System (implementation supplied; local verification pending)
- [ ] Step 8. Game Save and Load System
- [ ] Step 9. AI Opponent Implementation
- [ ] Step 10. Match History and Replay

### Phase 3 — Project Completion
- [ ] Step 11. Console UI and Design Improvement
- [ ] Step 12. Testing and Debugging
- [ ] Step 13. Project Report and Documentation
- [ ] Step 14. Final Release and Submission

## 12. How to Build and Run

Requirements: Windows 10/11, GCC (MinGW-w64), Git for cloning, and optionally Visual Studio Code.

```powershell
git clone https://github.com/tatada0987/C-Gomoku.git
cd C-Gomoku
code .
```

Run the following from the project root:

```powershell
gcc src/main.c src/board.c src/input.c src/game.c src/menu.c src/history.c -Iinclude -Wall -Wextra -o gomoku.exe
if ($LASTEXITCODE -eq 0) { .\gomoku.exe }
```

Conditional execution prevents an outdated executable from running after a failed compilation. If the repository is already cloned, open the existing project instead of cloning again.

### Build and Run Automated Tests

```powershell
gcc tests/test_game.c src/board.c src/game.c src/history.c -Iinclude -Wall -Wextra -o test_game.exe
if ($LASTEXITCODE -eq 0) { .\test_game.exe }
```

Expected success message: `All game logic tests passed.` Do not disable assertions with `-DNDEBUG` when running these tests. The test executable is separate from the game executable.


### Build and Run Stack and Undo Tests

```powershell
gcc tests/test_history.c src/board.c src/game.c src/history.c -Iinclude -Wall -Wextra -o test_history.exe
if ($LASTEXITCODE -eq 0) { .\test_history.exe }
```

Expected: `All history and undo tests passed.`

## 13. Controls

| Key | Action |
|---|---|
| Up / Down / Left / Right Arrow | Move cursor |
| Enter | Place the current player's stone |
| U or u | Undo one move during an active match |
| ESC | Return from match or rules to main menu; exit from main menu |

| Symbol | Meaning |
|---|---|
| + | Empty position |
| X | Black stone |
| O | White stone |
| [+] | Cursor on empty position |
| [X] | Cursor on black stone |
| [O] | Cursor on white stone |

In the main menu, Up/Down selects an option and Enter confirms. In the result prompt, any arrow key toggles YES/NO, Enter confirms, and ESC returns to the main menu. The rules screen accepts Enter or ESC to return.

## 14. Gameplay System

The game initializes the board and GameState, displays the current state, reads keyboard input, and processes cursor movement or stone placement. Only a valid move increments moveCount. The result of that move is evaluated before switching turns.

```text
Successful placement -> Push move record -> Increment move count
    -> Check victory -> If won, store winner and finish
    -> Check draw -> If drawn, finish
    -> Otherwise switch player and continue
```

### Keyboard and Cursor Control

The Windows-specific `_getch()` function from `conio.h` reads keys without waiting for Enter. Extended arrow keys require two reads. Cursor movement uses pointer parameters and boundary checks. The current cell is rendered using brackets.

### Victory Detection

`checkWin()` checks the last placed stone along four axes: (0,1), (1,0), (1,1), and (1,-1). `countDirection()` counts adjacent stones of the same color, stopping at the board edge, empty space, or opposing stone. The final count is one plus the counts in both opposite directions. A count of at least five wins. The search is O(N) in board side length N, with O(1) additional memory.

### Draw Detection

`checkDraw()` tests whether moveCount equals 225 and winner is EMPTY. This is O(1) and relies on the invariant that every successful placement increments moveCount exactly once. Undo maintains that invariant by removing one occupied cell and decrementing moveCount. Future loading must preserve it too. Victory is checked first.

### Game Completion

`playMove()` rejects moves when the game is finished or no longer running. The main loop displays the final board, winner or draw, and total move count; further placement and movement are disabled until the player starts a new match or leaves the result screen.

### Menu and Restart

The application loop calls `showMainMenu()` and dispatches a `MenuOption` value. `playGame()` manages a match; `displayGame()` and `displayResult()` render it. `showRules()` displays the rules. `askRestart()` returns 1 for YES and 0 for NO or ESC. YES calls `initGame()` to clear the board, reset the center cursor, restore BLACK, reset moveCount, clear the history stack and clear all result flags. NO returns to the main menu. ESC during a match abandons the current match without saving. The selection wraps using modulo; the rematch prompt toggles between two options and refreshes only the selection line with carriage return and fflush(stdout).

### Undo System

Each successful move is pushed onto the history stack before result evaluation. Undo peeks at the most recent record, checks it against the board and count, pops it, clears that cell, decrements the count, and restores the player and cursor to the undone move. Empty history and finished matches reject undo without changing state. Stack operations and undo take O(1) time; the stack uses O(N^2) storage.

## 15. Testing and Validation

| Test | Expected result |
|---|---|
| Initialization | Empty board; black first; center cursor; zero moves |
| Keyboard input and boundaries | Valid movement, no out-of-range indices |
| Valid placement and turn | Correct color, one additional move, turn alternates |
| Duplicate or invalid move | Board, turn and move count unchanged |
| Four axes, both colors | Five consecutive stones win |
| Four stones | No victory |
| Six or more stones | Victory under freestyle rules |
| Middle placement / edges | Correct bidirectional counting |
| Opponent or empty space | Search stops |
| Invalid win coordinates | No victory and safe return |
| Full board with no winner | Draw |
| Winning final move | Victory takes priority over draw |
| Moves after game over | Rejected |
| Reinitialization | Board and result flags reset |
| Final result and ESC | Correct result displayed; ESC returns to menu |
| Main menu navigation | Up/Down wrap; Enter selects; ESC exits |
| Rules screen | Enter or ESC returns to menu |
| Rematch YES | Empty board, center cursor, black first, zero moves, cleared result flags |
| Rematch NO | Returns to main menu |
| Repeated rematches | No stale game data or recursive match calls |
| Invalid menu key | Selection remains unchanged |
| Stack capacity and LIFO | Push/pop/peek preserve order and reject overflow/underflow |
| Undo | Remove latest stone, restore turn and cursor, decrement count |
| Empty or finished match undo | Reject without changing state |
| Restart | Clear move history |

The supplied test source passed against a reconstruction of the board and game modules in a Linux GCC environment with AddressSanitizer and UndefinedBehaviorSanitizer. This is a reference logic check, not a verification of the developer's Windows working copy. Local results should be recorded in the development log.

## 16. Current Limitations

- Leaving a match discards its current state; persistence is not implemented.
- Menu and rematch interaction require local Windows verification.
- Undo is available only during an active match; no redo is provided. Persistence, AI, and match history remain planned.
- Windows-specific keyboard handling limits portability of the interactive application.
- Console clearing with system("cls") may cause flicker.
- The console uses text-based graphics.
- The draw counter assumes synchronized board and move-count state.

## 17. Expected Outcomes

The project demonstrates practical C programming, data structures, algorithm design, state management, modular architecture, testing, documentation, and version control. Future AI and persistence features will extend the completed core gameplay.

## 18. Project Documentation

- [Program Design Document](docs/design.md)
- [Development Log](docs/development-log.md)
- [Automated Logic Tests](tests/test_game.c)
- [Undo and Stack Tests](tests/test_history.c)

Final screenshots, measured test results, related research, discussion, and the project report will be added as development progresses.

## 19. Project Status

**Status:** In Development  
**Current stage:** Step 7 — Undo System  
**Last updated:** December 7, 2026

Steps 1–4 are reported complete. Development has advanced through Steps 5 and 6 at the developer’s request; detailed local results are not recorded. Step 7 implementation is supplied; local compilation, undo tests and upload remain pending. After verification, seven of fourteen stages (50%) will be complete. Next stage: save and load.

## 20. References

- C Programming Course Materials (2026).
- C Programming Final Project Guidelines (2026), pp. 1 and 8.
- OpenAI ChatGPT — development assistance, algorithm explanations, sample code, tests, and documentation drafts (November–December 2026).

Record any additional materials actually consulted, their authors, URLs, licenses, and modifications. The use of AI-assisted examples must follow course rules; this acknowledgment does not establish permission to submit generated code as independent work.

## 21. Author

- GitHub account: tatada0987
- Project: University C Programming Final Project
- Development year: 2026
- Development team: Individual project

## 22. Copyright and Attribution

This repository is maintained for academic purposes. External code and resources must be identified with appropriate attribution, license information, and descriptions of modifications. AI-assisted material must be disclosed as required by the instructor. No claim of exclusive authorship is made for material not independently authored. Development changes are recorded using Git and GitHub.
