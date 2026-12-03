# C-Gomoku

## Gomoku Game in C

## 1. Project Overview

This project is a console-based Gomoku (Five in a Row)
game developed using the C programming language.

The objective of the game is to place five or more stones
consecutively in a horizontal, vertical, or diagonal
direction before the opponent.

This project is developed as a final project for a C
programming course during the second semester of 2026.

## 2. Project Motivation

I selected Gomoku because I am interested in game
programming and want to apply the programming concepts
learned in the C programming course to an actual game.

Although Gomoku has relatively simple rules, its
implementation requires various programming techniques,
including array management, input handling, game logic,
data structures, and search algorithms.

By implementing additional features such as an AI opponent,
game saving, and match history, I aim to improve both my
programming skills and understanding of game development.

## 3. Project Objectives

- Improve C programming and problem-solving skills.
- Understand two-dimensional arrays, functions, and pointers.
- Apply structures and data structures to game development.
- Implement keyboard input and cursor control.
- Implement game rules and victory detection algorithms.
- Develop a computer opponent using search algorithms.
- Implement file input and output for game data management.
- Understand modular programming.
- Gain experience in version control using Git and GitHub.

## 4. Game Rules

The game follows the freestyle Gomoku rules.

- The game board consists of 15 rows and 15 columns.
- The black player moves first.
- Black and white players take turns placing stones.
- Stones can only be placed on empty positions.
- A player wins by connecting five or more stones
  horizontally, vertically, or diagonally.
- If the board becomes full without a winner,
  the game ends in a draw.
- Players can choose to restart after a game ends.

These rules describe the intended final game.
Some rules are still under development.

## 5. Features

### Core Features

- [x] 15x15 Gomoku board
- [x] Board initialization and display
- [x] Row and column indicators
- [x] Keyboard input system
- [x] Cursor movement
- [x] Cursor position highlighting
- [x] Board boundary validation
- [x] Stone placement
- [x] Duplicate move prevention
- [x] Move counter
- [x] Game termination using the ESC key
- [ ] Two-player game mode
- [ ] Turn management
- [ ] Win detection
- [ ] Draw detection
- [ ] Main menu
- [ ] Restart system

### Additional Features

- [ ] Undo system
- [ ] Game save and load system
- [ ] Player vs AI mode
- [ ] Random move AI
- [ ] Heuristic evaluation AI
- [ ] Minimax algorithm
- [ ] Alpha-Beta Pruning
- [ ] AI difficulty settings
- [ ] Match history
- [ ] Win and loss statistics
- [ ] Game replay
- [ ] Improved console interface

## 6. Development Environment

| Category | Technology |
|----------|------------|
| Programming Language | C |
| IDE | Visual Studio Code |
| Compiler | GCC (MinGW-w64) |
| Operating System | Windows |
| Version Control | Git |
| Repository Hosting | GitHub |
| Application Type | Console Application |

## 7. Technologies and Programming Concepts

### Currently Used

- Two-dimensional arrays
- Variables and macro constants
- Conditional statements
- Nested loops
- Switch statements
- Functions
- Pointer parameters
- External variable declarations
- Header files
- Modular programming
- Real-time keyboard input
- Game loop
- Input validation
- Console screen management

### Planned Technologies

- Structures
- Stack data structure
- File input and output
- Recursion
- Directional search algorithms
- Random number generation
- Heuristic evaluation
- Minimax algorithm
- Alpha-Beta Pruning

## 8. Project Structure

```text
C-Gomoku/
├── src/
│   ├── main.c
│   ├── board.c
│   └── input.c
├── include/
│   ├── board.h
│   └── input.h
├── docs/
│   ├── design.md
│   └── development-log.md
├── .gitignore
└── README.md
```

### Module Description

| File | Description |
|------|-------------|
| main.c | Main game loop and program execution |
| board.c | Board initialization, display, and stone placement |
| board.h | Board constants and function declarations |
| input.c | Keyboard input and cursor movement |
| input.h | Keyboard constants and function declarations |
| design.md | Program design document |
| development-log.md | Development process and troubleshooting records |
| .gitignore | Specifies files excluded from version control |
| README.md | Project overview and execution instructions |

Additional source files and directories will be added
as the project progresses.

## 9. Program Architecture

The program uses a modular structure to separate
different responsibilities.

```text
             main.c
                |
      +---------+---------+
      |                   |
   board.c             input.c
      |                   |
   board.h             input.h
```

- The main module manages the game loop.
- The board module manages board data and stone placement.
- The input module manages keyboard input and cursor movement.

This structure improves code readability, maintainability,
and future extensibility.

## 10. Board Data Structure

The game board is represented using a two-dimensional
integer array.

```c
#define BOARD_SIZE 15

int board[BOARD_SIZE][BOARD_SIZE];
```

Each position stores one of the following values:

| Value | Constant | Description |
|-------|----------|-------------|
| 0 | EMPTY | Empty position |
| 1 | BLACK | Black stone |
| 2 | WHITE | White stone |

The internal array indices range from 0 to 14,
while the displayed coordinates range from 1 to 15.

## 11. Development Roadmap

### Phase 1. Core Gameplay

- [x] Step 1. Project Planning and Environment Setup
- [x] Step 2. Gomoku Board Implementation
- [x] Step 3. Keyboard Input and Cursor Control
- [ ] Step 4. Turn-Based Gameplay
- [ ] Step 5. Win and Draw Detection
- [ ] Step 6. Main Menu and Restart System

### Phase 2. Advanced Features

- [ ] Step 7. Undo System
- [ ] Step 8. Game Save and Load System
- [ ] Step 9. AI Opponent Implementation
- [ ] Step 10. Match History and Replay

### Phase 3. Project Completion

- [ ] Step 11. Console UI and Design Improvement
- [ ] Step 12. Testing and Debugging
- [ ] Step 13. Project Report and Documentation
- [ ] Step 14. Final Release and Submission

## 12. How to Build and Run

### Requirements

- Windows 10 or Windows 11
- GCC (MinGW-w64)
- Git
- Visual Studio Code (recommended)

### Step 1. Clone the Repository

```powershell
git clone https://github.com/tatada0987/C-Gomoku.git
```

### Step 2. Open the Project

Navigate to the project directory.

```powershell
cd C-Gomoku
```

Open the project folder in Visual Studio Code.

```powershell
code .
```

### Step 3. Compile the Program

Open the terminal in the project root directory
and enter the following command:

```powershell
gcc src/main.c src/board.c src/input.c -Iinclude -Wall -Wextra -o gomoku.exe
```

### Step 4. Run the Program

Execute the compiled program.

```powershell
.\gomoku.exe
```

The program displays an interactive 15x15 Gomoku
board in the console.

## 13. Controls

| Key | Action |
|-----|--------|
| Up Arrow | Move the cursor up |
| Down Arrow | Move the cursor down |
| Left Arrow | Move the cursor left |
| Right Arrow | Move the cursor right |
| Enter | Place a stone |
| ESC | Exit the game |

### Board Symbols

| Symbol | Description |
|--------|-------------|
| + | Empty space |
| X | Black stone |
| O | White stone |
| [+] | Cursor on an empty space |
| [X] | Cursor on a black stone |
| [O] | Cursor on a white stone |

## 14. Gameplay System

The current program follows the basic game loop below.

```text
Start Program
      |
Initialize Board
      |
Display Board and Cursor
      |
Read Keyboard Input
      |
Process Input
      |
Update Game State
      |
Refresh Console
      |
Repeat Until ESC Is Pressed
      |
Exit Program
```

### Keyboard Input

The keyboard input system uses the _getch() function
provided by conio.h.

Extended keyboard codes are processed to detect
arrow key inputs without requiring the Enter key.

### Cursor Movement

The cursor position is managed using row and column
variables.

Pointer parameters are used to update the cursor
coordinates directly.

Boundary validation prevents the cursor from moving
outside the game board.

### Stone Placement

Before placing a stone, the program checks:

1. Whether the position is inside the board.
2. Whether the position is empty.
3. Whether the stone type is valid.

The move counter increases only when a stone is
successfully placed.

## 15. Testing and Validation

The following test cases are used to verify the
current implementation.

| Test Case | Expected Result |
|-----------|-----------------|
| Board initialization | All positions are empty |
| Board display | A 15x15 board is displayed |
| Initial cursor position | Cursor starts at (8, 8) |
| Arrow key input | Cursor moves correctly |
| Boundary validation | Cursor remains inside the board |
| Enter key input | A black stone is placed |
| Duplicate placement | Invalid move is rejected |
| Move counter | Increases only after a valid move |
| Invalid keyboard input | No unintended action occurs |
| ESC key input | Program terminates normally |

Test results and troubleshooting details are recorded
in the development log.

## 16. Current Limitations

- Only black stones can currently be placed.
- Black and white turn management is not yet available.
- Two-player gameplay is not yet complete.
- Win and draw detection are not yet implemented.
- AI opponents are not yet available.
- The console may flicker when refreshing the screen.
- The game currently uses text-based graphics.

These limitations will be addressed in future
development stages.

## 17. Expected Outcomes

Through this project, I aim to improve my programming
skills, understand fundamental game development
principles, and develop a fully functional Gomoku
game using C.

The completed project is expected to demonstrate
practical applications of:

- C programming fundamentals
- Data structures
- Algorithm design
- Game state management
- Artificial intelligence algorithms
- File input and output
- Software testing
- Modular program design
- Software documentation
- Version control

## 18. Project Documentation

Detailed information about the project design and
development process is available in the following documents.

- [Program Design Document](docs/design.md)
- [Development Log](docs/development-log.md)

Additional documentation, test results, screenshots,
and the final project report will be added as
development progresses.

## 19. Project Status

**Status: In Development**

**Current Stage: Step 3 - Keyboard Input and Cursor Control**

The board implementation, keyboard input system,
cursor movement, and stone placement system have
been implemented.

The next development stage will focus on turn-based
gameplay and two-player game management.

### Development Progress

| Stage | Status |
|-------|--------|
| Project setup | Completed |
| Board implementation | Completed |
| Keyboard control | Completed |
| Turn management | Planned |
| Win and draw detection | Planned |
| Main menu and restart | Planned |
| Undo system | Planned |
| Save and load system | Planned |
| AI opponent | Planned |
| Match history and replay | Planned |
| UI improvement | Planned |
| Testing and debugging | Planned |
| Final documentation | Planned |
| Final release | Planned |

Overall Progress: 3 / 14 Development Stages

## 20. References

- C Programming Course Materials
- C Programming Final Project Guidelines

Additional references, external resources, and
third-party code acknowledgments will be documented
when used during development.

## 21. Author

- Developer: tatada0987
- Project Type: University C Programming Final Project
- Development Year: 2026
- Development Team: Individual Project

## 22. Copyright

This repository is maintained for an academic
C programming final project.

Any external code or resources used in the project
will be documented with appropriate attribution,
license information, and descriptions of modifications.

All development activities and changes are recorded
through Git and GitHub.
