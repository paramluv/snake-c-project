Snake Game in C

1. Project Overview

This project implements the classic Snake game using the C programming language and the raylib graphics library.

The player controls a snake moving automatically around a rectangular grid. The objective is to collect food, increase the snake's length and achieve the highest possible score without colliding with the walls or the snake's own body.

The player wins when the snake occupies the entire board.

The project was developed collaboratively using Git and GitHub, with separate feature branches, issues, commits and pull requests.


2. Game Features

- 20 x 20 game grid.
- Automatic time-controlled snake movement.
- Arrow keys and WASD controls.
- Prevention of opposite-direction movement.
- Dynamic snake growth.
- Random food generation on unoccupied cells.
- Wall and self-collision detection.
- Vacating-tail collision exception.
- Normal and Hard difficulty levels.
- Progressive movement speed.
- Pause and resume functionality.
- Current score and persistent high score.
- Start menu, Game Over and Victory screens.
- Game restart functionality.
- Dynamic memory allocation and cleanup.


3. Technologies Used

- C programming language (C11)
- Raylib 5.5
- Clang compiler
- Make
- Git and GitHub
- Visual Studio Code
- AddressSanitizer
- UndefinedBehaviorSanitizer
- macOS leaks


4. Project Structure

```text
snake-c-project/
|
|-- include/
|   |-- config.h
|   |-- food.h
|   |-- game.h
|   |-- menu.h
|   |-- score.h
|   |-- snake.h
|   |-- timing.h
|   |-- types.h
|   |-- ui.h
|
|-- src/
|   |-- food.c
|   |-- game.c
|   |-- main.c
|   |-- menu.c
|   |-- score.c
|   |-- snake.c
|   |-- timing.c
|   |-- ui.c
|
|-- tests/
|   |-- test_food.c
|   |-- test_game.c
|   |-- test_menu.c
|   |-- test_score.c
|   |-- test_snake.c
|   |-- test_timing.c
|   |-- test_ui.c
|
|-- docs/
|   |-- test-checklist.md
|
|-- Makefile
|-- README.md
|-- .gitignore
```

5. Module Responsibilities

main.c - Window initialization and main game loop.

game.c - Game state and gameplay integration.

snake.c - Snake movement, growth and collision detection.

food.c - Random food generation.

score.c - Persistent high-score management.

menu.c - Start menu and difficulty selection.

timing.c - Movement timing and speed progression.

ui.c - Board, score and game screen rendering.

types.h - Shared structures and enumerations.

config.h - Game configuration constants.


6. Data Structures

The project uses structures, nested structures, enumerations, pointers and dynamically allocated arrays.

Position

Stores the x and y coordinates of an object on the game board.

Segment

Contains a Position structure representing one segment of the snake.

Snake

Contains:
- A pointer to a dynamically allocated array of segments.
- Current snake length.
- Current array capacity.
- Current movement direction.

Food

Contains the food position and its active status.

Direction

An enumeration representing the four possible movement directions:
- UP
- DOWN
- LEFT
- RIGHT

GameStatus

An enumeration representing the current game state:
- MENU
- PLAYING
- PAUSED
- GAME_OVER
- WON

GameState

The central structure containing:
- Snake structure.
- Food structure.
- Pending movement direction.
- Current score.
- High score.
- Movement interval.
- Movement timer.
- Game status.
- Selected difficulty.

The GameState structure is dynamically allocated and passed to functions through pointers.

Mutable game state is not stored in global variables.


7. Dynamic Memory Management

The project uses dynamic memory allocation to manage the game state and snake segments.

calloc()

Allocates and initializes the GameState structure.

malloc()

Allocates the initial snake segment array.

The initial snake length is 3 and the initial array capacity is 4.

realloc()

Expands the snake segment array when its capacity is reached.

The capacity doubles whenever additional space is required.

Example:

4 -> 8 -> 16 -> 32 -> 64 -> 128 -> 256 -> 512

A temporary pointer is used to preserve the original allocation if reallocation fails.

free()

Releases dynamically allocated memory.

Snake memory is released before restarting the game and when the application terminates.

The GameState structure is released when the application closes.

Memory allocation failures are checked before allocated memory is accessed.


8. Game Architecture

The main game loop separates input, update and rendering.

Initialize game
      |
      v
Process input
      |
      v
Update game state
      |
      v
Draw game
      |
      v
Repeat until window closes
      |
      v
Release allocated memory

Input

The game_input() function processes keyboard input and updates the requested direction or game status.

Update

The game_update() function manages:
- Movement timing.
- Snake movement.
- Collision detection.
- Food consumption.
- Snake growth.
- Score updates.
- Speed progression.
- Victory detection.

Rendering

The game_draw() function displays the game board, snake, food, scores and appropriate game screens.


9. Game Mechanics

Snake Movement

The snake moves automatically according to its movement interval.

Each body segment follows the previous segment's position.

The head moves one cell in the selected direction.

Opposite-direction movement is prevented.

Direction requests are validated against the actual movement direction to prevent illegal reversals caused by rapid keyboard input.

Food Generation

The food generation algorithm counts all unoccupied cells and randomly selects one of them.

Food cannot appear on a snake segment.

If no unoccupied cells remain, the game enters the WON state.

Collision Detection

The game detects:
- Movement outside the game board.
- Movement into the snake's own body.

Movement into the previous tail position is permitted when the tail moves away during the same movement step.

Scoring

The score increases by one whenever food is collected.

The highest score is stored in highscore.txt and loaded when the application starts.

Missing or malformed high-score files are handled safely.


10. Difficulty and Speed Progression

Normal difficulty:
Initial movement interval of 0.20 seconds.

Hard difficulty:
Initial movement interval of 0.12 seconds.

The movement interval decreases by 0.02 seconds after every five collected foods.

The minimum movement interval is 0.07 seconds.

A smaller movement interval results in faster snake movement.


11. Installation Requirements

- macOS
- Clang compiler
- Make
- Raylib graphics library

No additional image, sound or font assets are required. The game uses raylib's built-in drawing functions and default font.

Option 1 - Install raylib using Homebrew.

brew install raylib

The Makefile automatically obtains the Homebrew installation directory using brew --prefix.

Option 2 - Install raylib manually.

Download raylib 5.5:

https://github.com/raysan5/raylib/releases/tag/5.5

Extract the raylib source code and place the raylib directory inside:

$HOME/Libraries/

The expected source directory is:

$HOME/Libraries/raylib/src

Compile raylib using the following commands:

cd "$HOME/Libraries/raylib/src"
make PLATFORM=PLATFORM_DESKTOP RAYLIB_LIBTYPE=STATIC

This creates the libraylib.a static library.

The Makefile supports both installation methods.

No developer-specific absolute file paths are required.

The final build was verified on macOS 15.8.1 using the manual raylib installation method.


12. Building and Running

Clone the repository:

git clone https://github.com/paramluv/snake-c-project.git

Navigate into the project directory:

cd snake-c-project

Build the project:

make

Run the game:

make run

Remove compiled files:

make clean

If the repository is private, GitHub access permission is required before cloning.


13. Controls

1 - Start Normal difficulty.
2 - Start Hard difficulty.
Arrow keys - Change direction.
WASD - Change direction.
P - Pause or resume.
R - Restart after Game Over or Victory.
M - Return to menu after Game Over or Victory.
ESC - Exit application.


14. Testing

The project includes individual module tests and complete gameplay integration tests.

test_snake.c - Snake mechanics and dynamic allocation.

test_food.c - Food generation and occupied cells.

test_menu.c - Menu and difficulty selection.

test_score.c - High-score loading and saving.

test_timing.c - Movement timing and speed progression.

test_ui.c - Game screen rendering.

test_game.c - Complete gameplay integration.

Module Test Results

High-score module: 9/9 passed.
Start menu module: 6/6 passed.
Snake mechanics: 6/6 test groups passed.
Food generation: 5/5 passed.
Game screens: 6/6 passed.
Movement timing: 7/7 passed.
Gameplay integration: 12/12 passed.

Total: 51 successful tests and test groups.

Integration Test Results

All 12 automated integration tests passed:

1. Game creation.
2. Difficulty selection.
3. Automatic timed movement.
4. Food consumption, scoring and growth.
5. Wall collision and game over.
6. Self-collision and game over.
7. Vacating-tail exception.
8. Pause and resume.
9. Integrated speed progression.
10. Full-board victory.
11. 100 repeated game restarts.
12. Multiple movement steps per frame.

Memory Testing

The snake mechanics and gameplay integration tests were compiled and executed with AddressSanitizer and UndefinedBehaviorSanitizer.

All six snake mechanics test groups and all twelve gameplay integration tests passed without reported memory-access errors or undefined behaviour.

Memory-leak verification was performed using the macOS leaks tool on 16 December 2026.

All 12 integration tests passed, including 100 repeated restart cycles.

Result: 0 leaks for 0 total leaked bytes.

No memory leaks were detected during the executed integration tests.

Manual Testing

Manual gameplay testing was completed using the graphical application.

The manual testing checklist covers:
- Application launch.
- Start menu.
- Normal and Hard difficulty selection.
- Automatic movement.
- Arrow keys and WASD controls.
- Opposite-direction prevention.
- Rapid direction changes.
- Food consumption and snake growth.
- Score display.
- Pause and resume.
- Game Over screen.
- Restart functionality.
- Return to the main menu.
- High-score persistence.
- Application closing.

Individual manual test observations were not recorded separately.

Final Build Verification

The final version was successfully compiled and executed from the main branch without reported compiler errors or warnings.

Raylib initialized successfully and the application closed normally.

Running the Integration Tests

For a manual raylib installation, execute the following commands from the project directory:

mkdir -p build

clang -std=c11 -Wall -Wextra -Wpedantic -g \
-Iinclude \
-I"$HOME/Libraries/raylib/src" \
tests/test_game.c src/game.c src/snake.c \
src/food.c src/score.c src/menu.c \
src/timing.c src/ui.c \
-L"$HOME/Libraries/raylib/src" -lraylib \
-framework OpenGL -framework Cocoa \
-framework IOKit -framework CoreVideo \
-o build/test_game

mkdir -p build/test-run

(cd build/test-run && ../test_game)

To check for memory leaks:

(cd build/test-run && leaks --atExit -- ../test_game)

The separate test directory prevents the tests from modifying the game's actual high-score file.

For AddressSanitizer and UndefinedBehaviorSanitizer testing, add the following compiler options and rebuild the test executable:

-fsanitize=address,undefined
-fno-omit-frame-pointer

Detailed test results are available in:

docs/test-checklist.md


15. Individual Contributions

The project was developed collaboratively by two students.

Contribution Table

| Team member | Implemented functions and modules | Tests performed |
|---|---|---|
| Corina (paramluv) | snake.c, snake.h, snake_create(), snake_destroy(), snake_move(), snake_change_direction(), snake_grow(), snake_check_wall_collision(), snake_check_self_collision() | Snake initialization, movement, direction validation, dynamic memory allocation, array expansion, snake growth, wall collision and self-collision. |
| Zlata (cZlata) | food.c, food.h, score.c, score.h, menu.c, menu.h, ui.c, ui.h, timing.c, timing.h, gameplay integration in game.c | Food generation, high-score persistence, menu selection, game screens, movement timing, speed progression, 12 automated gameplay integration tests, 100 restart cycles, sanitizer testing and memory-leak verification. |
| Both members | Shared data structures, project architecture, module integration, GitHub collaboration and project documentation. | Gameplay verification and project integration. |

Student 1 - Corina (paramluv)

Main responsibilities:

- Snake data structures.
- Snake initialization and destruction.
- Snake movement.
- Direction validation.
- Dynamic memory allocation.
- Dynamic array expansion.
- Snake growth.
- Wall collision detection.
- Self-collision detection.
- Snake mechanics testing.
- Integration and project documentation.

Student 2 - Zlata (cZlata)

Main responsibilities:

- Graphical game board.
- Food generation.
- Start menu.
- Difficulty selection.
- High-score persistence.
- Pause, Game Over and Victory screens.
- Movement timing.
- Progressive difficulty.
- Gameplay integration.
- Automated integration testing.
- Final testing documentation.
- Final memory verification.

Shared Responsibilities

- Project planning.
- Shared data structures and interfaces.
- GitHub collaboration.
- Module integration.
- Gameplay verification.
- Project documentation.


16. GitHub Collaboration

The project was developed using:

- GitHub issues for task organization.
- Separate feature branches.
- Meaningful commits.
- Pull requests.
- Integration into the main branch.

Each student contributed individual modules and participated in the integration of the complete application.

Git history, feature branches, issues and pull requests are available in the GitHub repository.

Repository:

https://github.com/paramluv/snake-c-project


17. Final Conclusion

The project implements the classic Snake game with automatic movement, dynamic snake growth, collision detection, random food generation, difficulty selection, progressive speed, persistent high scores and multiple game states.

The application uses dynamically allocated structures and arrays with appropriate memory allocation checks and cleanup.

All documented module tests and automated integration tests passed successfully.

All 100 repeated restart cycles completed successfully.

No memory-access errors or undefined behaviour were reported during sanitizer testing.

No memory leaks were detected during the gameplay integration tests.

The final application was successfully compiled and executed.

Both students contributed to the development, testing and integration of the project.

The project is ready for submission.
