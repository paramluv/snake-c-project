# Snake Game in C

## Overview

This project is a classic Snake game developed in the C programming language using the [raylib](https://www.raylib.com/) graphics library.

The player controls a snake that moves around a grid, collects food, and grows in length. The objective is to achieve the highest possible score without hitting the walls or colliding with the snake's own body.

The project was developed collaboratively using Git and GitHub, with different features implemented on separate branches and integrated into the main branch.

## Features

- **Snake movement:** Control the snake in four directions.
- **Food generation:** Food appears randomly on unoccupied grid positions.
- **Snake growth:** The snake increases in length whenever it collects food.
- **Collision detection:** Detects collisions with walls and the snake's own body.
- **Start menu:** Choose between different difficulty levels.
- **Difficulty settings:** Normal and Hard modes with different movement speeds.
- **Progressive difficulty:** The snake becomes faster as the score increases.
- **Pause functionality:** Pause and resume the game.
- **Scoring system:** Tracks the current score and saves the highest score.
- **Game Over screen:** Displays the final score and high score.
- **Victory screen:** Displays when the player fills the entire board.

## Technologies Used

- C (C11)
- raylib
- Clang compiler
- Make
- Git and GitHub

## Project Structure

```text
snake-c-project/
│
├── include/
│   ├── config.h
│   ├── food.h
│   ├── game.h
│   ├── menu.h
│   ├── score.h
│   ├── snake.h
│   ├── timing.h
│   ├── types.h
│   └── ui.h
│
├── src/
│   ├── food.c
│   ├── game.c
│   ├── main.c
│   ├── menu.c
│   ├── score.c
│   ├── snake.c
│   ├── timing.c
│   └── ui.c
│
├── tests/
│   ├── test_food.c
│   ├── test_menu.c
│   ├── test_score.c
│   ├── test_snake.c
│   ├── test_timing.c
│   └── test_ui.c
│
├── docs/
│   └── test-checklist.md
│
├── Makefile
└── README.md
```

## Requirements

Before building the project, make sure you have:

- A C compiler (Clang or GCC).
- Make.
- raylib installed.

On macOS, raylib can be installed using Homebrew:

```bash
brew install raylib
```

## Building and Running

Clone the repository:

```bash
git clone https://github.com/paramluv/snake-c-project.git
```

Navigate into the project directory:

```bash
cd snake-c-project
```

Build the game:

```bash
make
```

Run the game:

```bash
make run
```

To remove compiled files:

```bash
make clean
```

## Controls

| Key | Action |
|---|---|
| Arrow keys / WASD | Move the snake |
| P | Pause / Resume |
| R | Restart after Game Over or Victory |
| M | Return to the main menu |
| Enter | Confirm menu selection |

## Testing

The project includes individual test files for the main components:

- `test_snake.c` – Snake creation, movement, growth, direction changes and collision detection.
- `test_food.c` – Food generation and food positioning.
- `test_menu.c` – Menu functionality.
- `test_score.c` – High-score loading and saving.
- `test_timing.c` – Movement timing and speed progression.
- `test_ui.c` – User interface functionality.

The project can also be compiled with compiler warnings enabled:

```bash
clang -std=c11 -Wall -Wextra -Wpedantic -Iinclude -fsyntax-only src/*.c
```

See `docs/test-checklist.md` for the testing checklist.

## High Score

The game stores the highest score in a local file named `highscore.txt`. The score is loaded when the game starts and updated whenever a new record is achieved.

## Contributors

Developed collaboratively as a C programming project using Git and GitHub.

