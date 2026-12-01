# Program Design Document

## 1. Program Objective

Develop a console-based Gomoku (Five in a Row) game that users can play using a keyboard.

## 2. Game Rules

- The game board consists of a 15 × 15 grid.
- Black plays first.
- Black and White take turns placing stones.
- Stones cannot be placed on occupied positions.
- A player wins when five or more stones of the same color are connected in a row.
- If the board is completely filled without a winner, the game ends in a draw.

## 3. Board Data Design

A two-dimensional array is used to manage the state of the game board.

- 0: Empty space
- 1: Black stone
- 2: White stone

## 4. Keyboard Controls

- Arrow Keys: Move the cursor
- Enter: Place a stone
- U: Undo the previous move
- S: Save the game
- ESC: Return to the main menu

## 5. Win Detection

The following four directions are checked based on the position of the last placed stone.

- Horizontal
- Vertical
- Downward diagonal (↘)
- Upward diagonal (↗)

## 6. Additional Implementation Goals

- Undo system using a stack data structure
- Game saving using file I/O
- AI based on heuristic evaluation
- Minimax algorithm
- Game history and replay system