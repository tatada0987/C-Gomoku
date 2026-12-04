# Development Log

## 2026-11-30

### Stage 1: Project Planning and Development Environment Setup

### Objectives
- Analyze the project topic and requirements.
- Create a GitHub repository.
- Verify the development environment.
- Design the basic project structure.

### Tasks Completed
- Describe the tasks that were actually completed.

### Issues Encountered
- Describe any issues encountered during the development process.

### Solutions
- Describe how the issues were resolved.

### Lessons Learned
- Describe what was learned during the development process.

### Next Steps
- Implement the Gomoku board using a two-dimensional array.

## Step 2. Gomoku Board Implementation

### Development Objectives
- Implement a 15x15 Gomoku board.
- Initialize and display the board.
- Separate source files and header files.

### Implemented Features
- Created a two-dimensional array for the game board.
- Created board.c and board.h.
- Implemented the initBoard() function.
- Implemented the printBoard() function.
- Added row and column numbers.
- Added symbols for black and white stones.

### Technologies Used
- Two-dimensional arrays
- Nested loops
- Macro constants
- External variable declarations
- Header files
- Modular programming

### Problems Encountered
- GCC could not locate the source files because the
  terminal was opened in the parent directory.
- The EMPTY, BLACK, and WHITE constants were not
  recognized during compilation.

### Troubleshooting
- Changed the working directory to the correct
  project folder.
- Checked the macro definitions in board.h.
- Checked the header file inclusion and compiler options.

### Test Results
- Compilation: Passed
- Board initialization: Passed
- Board display: Passed
- Black and white stone display: Passed

### Lessons Learned
- How to manage a game board using a two-dimensional array.
- How to separate declarations and implementations.
- How to compile multiple C source files using GCC.
- How to troubleshoot compilation errors.

### Next Steps
- Implement keyboard input.
- Implement cursor movement.
- Implement stone placement using the Enter key.

## 2026-12-03

### Step 3. Keyboard Input and Cursor Control

### Development Objectives

- Implement real-time keyboard input.
- Enable cursor movement using the arrow keys.
- Highlight the current cursor position.
- Prevent the cursor from moving outside the board.
- Implement stone placement using the Enter key.
- Prevent duplicate stone placement.
- Implement game termination using the ESC key.

### Implementation Details

- Created input.c and input.h.
- Implemented keyboard input using _getch().
- Defined constants for keyboard input.
- Implemented the getInput() function.
- Implemented the moveCursor() function.
- Modified printBoard() to display the cursor.
- Implemented the placeStone() function.
- Added board boundary validation.
- Added occupied position validation.
- Implemented a continuous game loop.
- Added a move counter and status messages.

### Technologies Used

- conio.h and _getch()
- Pointer parameters
- Switch statements
- While loops
- Macro constants
- Two-dimensional arrays
- Conditional statements
- Modular programming
- Console screen management

### Design Considerations

- Extended keyboard inputs require two calls to
  _getch().
- Cursor coordinates must remain within the valid
  board boundaries.
- Stone placement must be rejected when a position
  is already occupied.
- The move counter must increase only after a
  successful move.

### Test Results

- Compilation: Pending verification
- Keyboard input: Pending verification
- Cursor movement: Pending verification
- Boundary validation: Pending verification
- Stone placement: Pending verification
- Duplicate move prevention: Pending verification
- Move counter: Pending verification
- Game termination: Pending verification

### Lessons Learned

- How to handle real-time keyboard input in C.
- How extended keyboard codes work.
- How to modify original variables using pointers.
- How to validate two-dimensional array indices.
- How to implement a basic game loop.
- How to separate input handling from game logic.

### Current Limitations

- Only black stones can be placed.
- Turn management has not been implemented.
- Win and draw detection are not available.
- Clearing the console may cause screen flickering.

### Next Steps

- Implement black and white player turns.
- Implement two-player gameplay.
- Display the current player.
- Change turns only after a successful move.
