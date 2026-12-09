# Development Log

## C-Gomoku

- Language: C
- Environment: Windows / Visual Studio Code / GCC
- Version control: Git and GitHub
- Project type: Individual university C programming final project (2026)

---

## 2026-11-30

### Step 1. Project Planning and Environment Setup

**Objectives:** Select the project, analyze the requirements, plan the development roadmap, prepare the compiler and repository, and establish the initial folder structure.

**Development work:** Selected a console-based Gomoku game, defined the intended freestyle rules and 15x15 board, created the C-Gomoku repository, prepared README.md and documentation, and organized the project for modular development.

**Technologies:** C, VS Code, GCC, Git, GitHub, Markdown.

**Problems and troubleshooting:** The repository was initially cloned inside another project directory. Windows also reported that the folder was in use when attempting to move it. Closing applications and moving the repository as a complete folder were recommended. GCC setup using MSYS2 UCRT64 and the Windows PATH was explained. The exact folder-locking process was not confirmed.

**Results:** The project environment was prepared and development proceeded to the board implementation. GCC was subsequently confirmed to execute compiler commands.

**Lessons learned:** Repository organization, independent project directories, compiler setup, and development documentation.

**Next steps:** Create and render the board using a two-dimensional array.

---

## 2026-12-01

### Step 2. Gomoku Board Implementation

**Objectives:** Implement and initialize the 15x15 board, display coordinates and stone symbols, and separate declarations from implementations.

**Development work:** Created board.c and board.h, defined BOARD_SIZE, EMPTY, BLACK and WHITE, introduced the shared two-dimensional array, and implemented initBoard() and printBoard(). Test stones were used to verify rendering.

**Technologies:** Arrays, nested loops, conditions, macro constants, extern declarations, headers, modular programming.

### Problems Encountered and Troubleshooting

1. **Incorrect source path:** GCC reported `src/main.c: No such file or directory` and `src/board.c: No such file or directory`. The actual repository was nested inside another C-Gomoku folder. Changing into the inner directory resolved source file lookup.
2. **Undefined constants:** GCC reported EMPTY, BLACK and WHITE as undeclared. The recommended checks were the macro definitions, header inclusion, saved file contents and -Iinclude. The exact original cause was not independently confirmed.
3. **Git push rejected:** The remote contained changes missing from the local branch. Errors included `fetch first` and `non-fast-forward`. The suggested integration command was `git pull --rebase origin main`. Git status later showed a rebase in progress, and `git rebase --continue` was recommended. The design document was also identified as untracked and was added to version control. Successful upload was reported.

### Results

| Item | Result |
|---|---|
| Source file lookup | Resolved |
| Board rendering and test stones | Observed in a subsequent console screenshot |
| Repository upload | Reported successful |
| Individual initialization tests | Detailed results not recorded |

**Lessons learned:** Managing arrays, compiling multiple source files, troubleshooting paths and headers, integrating remote changes, preserving Git history.

**Next steps:** Keyboard input and cursor control.

---

## 2026-12-03

### Step 3. Keyboard Input and Cursor Control

**Objectives:** Enable arrow-key movement, highlight the cursor, prevent out-of-bounds movement and duplicate placement, place stones with Enter, and exit with ESC.

**Development work:** Created input.c and input.h; introduced key constants; implemented getInput() with _getch() and extended-key handling; implemented moveCursor() with pointer parameters; extended printBoard() with cursor coordinates; added placeStone() with coordinate, occupancy, and stone-type validation; introduced the game loop, move counter, and status messages. Updated the build instructions and README.

**Technologies:** conio.h, _getch(), pointers, switch statements, while loops, macros, input validation, modular programming, console screen management.

**Design considerations:** Only valid keys should trigger actions. Cursor indices must remain within the board. Only successful placements increment the move counter. Each rendered cell occupies three characters to keep alignment stable.

| Test | Expected result |
|---|---|
| Arrow input | Correct cursor movement |
| Bounds | No movement outside board |
| Enter | Black stone placed |
| Duplicate | Move rejected |
| Move counter | Increment only after successful placement |
| ESC | Program exits |

**Results:** The keyboard control stage was reported complete before Step 4. Individual test outcomes were not recorded separately.

**Lessons learned:** Extended keyboard codes, real-time input, pointer-based updates, game loops, validation, and separating input from board logic.

**Limitations at this stage:** Black stones only; no turn switching, victory detection, or draw detection; possible console flicker.

**Next steps:** Introduce GameState and local two-player turn management.

---

## 2026-12-04

### Step 4. Turn-Based Gameplay

**Objectives:** Implement alternating black and white turns, display the current player, reject invalid moves without changing turns, and manage state using a structure.

**Development work:** Created game.c and game.h; defined GameState with cursorRow, cursorCol, currentPlayer, moveCount, and running; implemented initGame(), changeTurn(), playMove(), and getPlayerName(); integrated the board and input modules with main.c; updated the console interface and documentation.

**Technologies:** Structures, typedef, structure pointers, arrow operator, conditional statements, return values, function reuse, state management, modular programming.

### Problem Encountered: Outdated Executable

Running gomoku.exe displayed the old Step 2 board with four predefined central stones. The current player and move count were absent, and the program terminated immediately. The supplied main.c was reviewed and matched the Step 4 design. An outdated executable or unsuccessful rebuild was identified as the likely cause.

**Troubleshooting procedure:** Save all source files, inspect the saved main.c, remove the outdated executable if necessary, rebuild all source modules, inspect the compiler exit code, and execute only after successful compilation.

```powershell
gcc src/main.c src/board.c src/input.c src/game.c -Iinclude -Wall -Wextra -o gomoku.exe
if ($LASTEXITCODE -eq 0) { .\gomoku.exe }
```

**Result:** Successful execution was reported after troubleshooting. A later git status screenshot showed board.h and board.c as modified and input.h and input.c as untracked. Committing these dependencies was recommended so a fresh clone could be compiled. The developer subsequently reported completing Step 4 code and documentation updates.

### Test Results

| Item | Result |
|---|---|
| Updated program launch | Reported successful |
| Outdated executable issue | Reported resolved |
| Game state and turn management implementation | Reported complete |
| Individual turn, counter, duplicate move and ESC tests | Detailed outcomes not separately recorded |

**Lessons learned:** Structure pointers, centralized state, function reuse, source versus executable files, recompilation, compiler exit codes, and tracking all required source files in Git.

**Limitations at this stage:** No victory/draw detection, no restart, undo, persistence or AI. Text rendering can flicker.

**Next steps:** Implement directional victory detection, draws, final results and move blocking.

---

## 2026-12-05

### Step 5. Win and Draw Detection

**Status:** Implementation and reference tests prepared. Local Windows integration, manual verification and GitHub upload are pending confirmation.

### Development Objectives

- Detect victories horizontally, vertically and along both diagonal axes.
- Count consecutive matching stones in opposite directions from the last move.
- Support five or more stones under freestyle rules.
- Detect a full-board draw and prioritize victory on the final move.
- Display the final board and match result.
- Prevent moves after match completion.
- Create repeatable automated tests.

### Implementation Details

The supplied Step 5 implementation makes the following changes:

- Add WIN_COUNT and gameOver, winner, isDraw to game.h.
- Reset all new result flags in initGame().
- Implement countDirection() and checkWin() using a four-direction vector array.
- Implement checkDraw() using the successful move counter.
- Modify playMove() to reject terminal-state moves and evaluate victory before draw and turn switching.
- Modify main.c to display the final board, winner or draw, total moves, and ESC instruction.
- Add tests/test_game.c for deterministic assertion-based testing.
- Update README.md and the program design document.

### Technologies Used

- Directional vectors and bidirectional linear search
- Nested array access and boundary validation
- Function return values and early termination
- Structure flags and state invariants
- Constant-time draw detection
- Assertion-based unit and integration testing

### Algorithm Design

For each of the four axes (0,1), (1,0), (1,1), and (1,-1), the winning line length equals one for the last stone plus the count of contiguous matching stones in both directions. A total of five or more wins. The search stops at a board boundary, empty cell, or opposing stone. The worst-case runtime is O(N) for board side length N, and auxiliary memory is O(1).

Draw detection compares moveCount against BOARD_SIZE * BOARD_SIZE after checking for victory. It relies on accurate move-count maintenance; future undo and load operations must preserve this invariant.

### Design Considerations

- Validate coordinates before indexing the array.
- Do not count the last stone twice.
- Check win before draw and before changing currentPlayer.
- Keep running and gameOver separate so the result remains visible.
- Reject further moves in both the main loop and game module.
- Test both colors, middle placements, edges, interrupted lines, overlines and final-cell outcomes.

### Reference Test Results

The supplied test source was compiled against reconstructed versions of the board and Step 5 game modules in a Linux GCC environment with `-Wall -Wextra -Werror` and AddressSanitizer/UndefinedBehaviorSanitizer. All assertions passed. This result does not establish that the developer's local files or interactive Windows build have passed.

| Reference logic test | Result |
|---|---|
| Four axes, both colors | Passed |
| Four-stone negative cases | Passed |
| Overline, edge and corner detection | Passed |
| Interrupted line and invalid coordinates/player | Passed |
| Valid turns and duplicate rejection | Passed |
| Winner recording and post-game rejection | Passed |
| State reinitialization | Passed |
| Full-board draw fixture | Passed |
| Final-cell victory priority fixture | Passed |

### Local Verification Checklist

| Test | Local result |
|---|---|
| Windows compilation | Pending |
| Automated test executable | Pending |
| Interactive horizontal / vertical wins | Pending |
| Both interactive diagonal wins | Pending |
| White winner display | Pending |
| Final board and result display | Pending |
| Post-game keyboard handling | Pending |
| ESC termination | Pending |
| GitHub commit and push | Pending |

Replace pending entries only after actual verification. No new local error has yet been reported for Step 5.

### Build Commands

```powershell
gcc src/main.c src/board.c src/input.c src/game.c -Iinclude -Wall -Wextra -o gomoku.exe
if ($LASTEXITCODE -eq 0) { .\gomoku.exe }
```

```powershell
gcc tests/test_game.c src/board.c src/game.c -Iinclude -Wall -Wextra -o test_game.exe
if ($LASTEXITCODE -eq 0) { .\test_game.exe }
```

### Learning Objectives and Review

- Explain why checking only the last move is sufficient under normal game progression.
- Explain how reversing a vector searches the opposite direction.
- Understand short-circuit boundary checks and early returns.
- Explain the importance of terminal-state flags and move-count invariants.
- Distinguish test fixtures from interactive game sessions.
- Record actual results instead of assuming that supplied code works locally.

### Current Limitations

The current design ends matches and displays results, but does not ask for a rematch yet. Main menu, undo, persistence, AI, replay and UI improvements remain planned. Windows interactive behavior is not covered by the reference logic tests.

### Next Steps

- Verify Step 5 on the local Windows environment and commit tested files.
- Implement main menu and replay/restart selection in Step 6.
- Reuse initGame() to reset the board, player and result flags.

---

## 2026-12-06

### Step 6. Main Menu and Restart System

**Status:** Implementation supplied; local integration, compilation, interaction tests and GitHub upload pending. The developer requested advancement after Step 5, but detailed local Step 5 results have not been recorded.

### Development Objectives

- Add keyboard-controlled main menu and rules screen.
- Allow local two-player match selection and application exit.
- Ask whether to play again after a victory or draw.
- Reuse initGame() to reset every board cell and game-state field.
- Return to the main menu after declining a rematch or pressing ESC.
- Separate application navigation, match execution and presentation.

### Implementation Details

- Prepare include/menu.h with MenuOption and menu function declarations.
- Prepare src/menu.c with showMainMenu(), showRules() and askRestart().
- Use parallel menu label/action arrays, modulo-based selection and two-option toggling.
- Refactor main.c into main(), playGame(), displayGame() and displayResult().
- Preserve existing board, input, game and automated game-logic test modules.
- Reuse initGame() on YES; return to the menu on NO or ESC.
- Use carriage return and fflush(stdout) to update rematch choices while preserving the final board.
- Update the build command and project documentation.

### Technologies and Design Considerations

Enumerations, arrays of string pointers, modulo arithmetic, switch statements, nested loops, static functions, const structure pointers, function reuse and console output buffering. The application loop remains separate from the match loop. A rematch does not recursively invoke playGame(). Existing victory and draw logic remains unchanged. ESC during a match discards the match without saving.

### Build and Run

```powershell
gcc src/main.c src/board.c src/input.c src/game.c src/menu.c -Iinclude -Wall -Wextra -o gomoku.exe
if ($LASTEXITCODE -eq 0) { .\gomoku.exe }
```

### Local Verification Checklist

| Test | Result |
|---|---|
| Windows compilation and launch | Pending |
| Main menu navigation and wrap | Pending |
| Two-player selection | Pending |
| Rules screen and return | Pending |
| Victory and draw result prompt | Pending |
| YES resets board, player, cursor, count and flags | Pending |
| NO and ESC return to main menu | Pending |
| ESC during active match | Pending |
| Repeated rematches | Pending |
| Invalid menu keys | Pending |
| Exit selection and main-menu ESC | Pending |
| Existing automated game logic tests | Pending |
| GitHub upload | Pending |

### Problems Encountered and Troubleshooting

No new Step 6 local error or test outcome has been reported yet. Record actual problems and solutions here after implementation.

### Learning Objectives

Explain enum-based menu dispatch, wraparound arithmetic, the distinction between application and match loops, const state parameters, and the benefits of reusing a single initialization function.

### Next Steps

Verify the menu workflow locally, rerun the existing game logic tests, commit the tested changes, and implement undo with a move-history stack in Step 7.

---

## 2026-12-07

### Step 7. Undo System Using a Stack

### Development Objectives

Implement a bounded move-history stack, record successful placements, and restore the board, turn, move count and cursor when undoing. Reuse initialization for rematches and prepare history for save/load and replay.

### Implementation Details

- Add history.h and history.c with Move and MoveHistory structures, push, pop, peek, empty/full checks and initialization.
- Embed MoveHistory in GameState and reset it in initGame().
- Record successful moves before evaluating results; reject or roll back placement if history cannot be stored.
- Add undoMove() with active-match and consistency checks.
- Accept U/u through getInput(); dispatch KEY_UNDO in the match loop and document it in the controls and rules screen.
- Add independent stack and undo tests and update build commands to link history.c.

### Technologies and Design Considerations

Structures, fixed-size arrays, LIFO stacks, pointer output parameters, bounds validation, state invariants and assertion-based testing. A 225-record capacity is sufficient for the 15x15 board. Undo is O(1) and restores the removed move's player and cursor. Invalid placement is not recorded. Completed matches cannot be undone.

### Verification

| Test | Result |
|---|---|
| Local Windows build and launch | Pending |
| Stack overflow, underflow, LIFO and peek | Pending local verification |
| Undo and turn/cursor/count restoration | Pending local verification |
| Empty history, duplicate move and post-result rejection | Pending local verification |
| Restart clears history | Pending local verification |
| Existing game tests | Pending local verification |
| U/u keyboard controls | Pending |
| GitHub upload | Pending |

### Problems Encountered

The developer reported unrecognized menu declarations (MenuOption, askRestart, showMainMenu) during compilation and a Git pathspec error when using git add menu.h. The proposed corrections were a unique header guard and complete declarations in include/menu.h, checking includes, and staging via git add include/menu.h. The final outcome was not explicitly reported.

### Learning Objectives

Understand the LIFO principle, stack top indexing, pointer output parameters, constant-time stack operations and synchronization of multiple representations of game state.

### Next Steps

Verify and commit Step 7, then implement file-based saving and loading with validation of the move history and game state.

---

## 2026-12-08

### Step 8. Game Save and Load

**Objectives:** Persist an active match, reconstruct the board and undo history, and reject invalid files.

**Implementation prepared:** Add save.h and save.c, define a versioned text snapshot, validate moves using playMove(), preserve the previous global board during failed validation, write a temporary save before replacement, and add S/s input and Load Game to the menu. One save slot is provided.

**Technologies:** fopen, fprintf, fscanf, fclose, strtol, structures, array copying, file replacement, and state reconstruction. The board and turn are derived from chronological moves instead of storing duplicate data.

### Step 9. AI Opponent — Skipped

The developer decided to omit the AI opponent and difficulty settings, focusing on local two-player gameplay and data management. Original stage numbers are retained.

### Step 10. Match History, Statistics and Replay

**Implementation prepared:** Add records.h and records.c, append completed matches with date/time and move history, calculate color-based win/draw totals, select previous matches and replay them using arrow keys. Record each completed match once before asking about a rematch. Exclude abandoned matches. Add test_save.c for persistence and record regression checks.

### Verification

| Test | Result |
|---|---|
| Linux reference build with sanitizers | Passed |
| Save, overwrite and restore | Passed in reference build |
| Undo after loading | Passed in reference build |
| Missing and duplicate-position saves | Passed in reference build |
| Completed match record and statistics | Passed in reference build |
| Windows compilation and keyboard UI | Pending local verification |
| Draw/white win record and replay navigation | Pending local verification |
| GitHub integration | Pending |

The reference build reconstructed the prior game logic and used a noninteractive input stub. It does not verify the developer's actual source files, Windows keyboard behavior or Windows-specific file replacement.

### Build Commands

```powershell
gcc src/main.c src/board.c src/input.c src/game.c src/menu.c src/history.c src/save.c src/records.c -Iinclude -Wall -Wextra -o gomoku.exe
if ($LASTEXITCODE -eq 0) { .\gomoku.exe }
gcc tests/test_save.c src/board.c src/game.c src/history.c src/save.c src/records.c src/input.c -Iinclude -Wall -Wextra -o test_save.exe
if ($LASTEXITCODE -eq 0) { .\test_save.exe }
```

### Learning Objectives and Next Steps

Understand serialization, file parsing, reconstruction of consistent game state, persistent records and replay. Verify local behavior and commit Steps 8 and 10, then proceed to Step 11 (console UI improvement). Record actual problems and solutions as development proceeds.

---

## 2026-12-09

### Step 11. Console UI and Design Improvement

**Objectives:** Improve console readability, reduce flicker, distinguish stones and show cursor, latest move and winning lines while preserving existing functionality.

**Implementation supplied:** Add ui.h/ui.c; integrate the presentation module with main.c, menu.c and records.c. Enable Windows virtual terminal processing and UTF-8 when available. Use cursor-home redraw and erase residual lines; fall back to full clearing in small or unsupported terminals. Provide ASCII stone fallback. Use the history stack to locate the latest retained move and scan four axes to identify winning stones. Keep save format and core game logic unchanged.

**Verification:** Linux syntax checks with reconstructed prior headers and winning-cell assertions (four axes, six stones, interrupted lines, edge cells and invalid coordinates) passed. Windows compilation, font alignment, redraw, persistence regression tests and repository integration are pending. Earlier missing test files were reported as untracked by Git; their final commit and test results are not confirmed.

**Build:**

```powershell
gcc src/main.c src/board.c src/input.c src/game.c src/menu.c src/history.c src/save.c src/records.c src/ui.c -Iinclude -Wall -Wextra -o gomoku.exe
if ($LASTEXITCODE -eq 0) { .\gomoku.exe }
```

**Learning objectives:** Understand separation of presentation from game logic, terminal modes, character encoding and rendering fallbacks. Next: Step 12, systematic regression testing and debugging.

---

## Overall Development Summary

| Step | Development stage | Status |
|---|---|---|
| 1 | Planning and environment setup | Completed (reported) |
| 2 | Board implementation | Completed (reported) |
| 3 | Keyboard input and cursor control | Completed (reported) |
| 4 | Turn-based gameplay | Completed (reported) |
| 5 | Win and draw detection | Implementation prepared; local verification pending |
| 6 | Main menu and restart | Implementation supplied; local verification pending |
| 7 | Undo | Implementation supplied; local verification pending |
| 8 | Save and load | Implementation supplied; local verification pending |
| 9 | AI opponent | Skipped |
| 10 | Match history and replay | Implementation supplied; local verification pending |
| 11 | Console UI improvement | Implementation supplied; local verification pending |
| 12 | Testing and debugging | Planned |
| 13 | Final documentation | Planned |
| 14 | Release and submission | Planned |

**Last updated:** December 9, 2026

**Attribution note:** ChatGPT provided development explanations, sample code, tests and documentation drafts. The developer must review, understand and independently implement or adapt the material according to the course's authorship and attribution requirements. Dates follow the recorded development stages; local results should be updated to match actual work.
