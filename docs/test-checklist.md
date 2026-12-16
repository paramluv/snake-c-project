SNAKE GAME - FINAL TESTING AND VERIFICATION REPORT

1. Testing Environment

Operating system: macOS 15.8.1
Architecture: X86-64
Programming language: C11
Compiler: Clang
Graphics library: Raylib 5.5
Development environment: Visual Studio Code
Final verification date: 16 December 2026

Testing tools:
- Automated assertions using assert().
- Manual functional testing.
- AddressSanitizer.
- UndefinedBehaviorSanitizer.
- macOS leaks tool.


2. High-Score Module - Issue #3

Tester: Student 2 (Zlata)
Test file: tests/test_score.c

Test 1: Missing high-score file.
Expected: Returns 0.
Result: PASS.

Test 2: Save and load high score.
Expected: Returns the saved score.
Result: PASS.

Test 3: Update high score.
Expected: Returns the updated score.
Result: PASS.

Test 4: Invalid text.
Expected: Returns 0.
Result: PASS.

Test 5: Negative score.
Expected: Returns 0.
Result: PASS.

Test 6: Empty file.
Expected: Returns 0.
Result: PASS.

Test 7: Mixed characters.
Expected: Returns 0.
Result: PASS.

Test 8: Integer overflow.
Expected: Returns 0.
Result: PASS.

Test 9: Attempt to save a negative score.
Expected: Preserves the previous score.
Result: PASS.

Conclusion:
All 9 automated tests passed successfully.


3. Start Menu and Difficulty Selection - Issue #5

Tester: Student 2 (Zlata)
Test file: tests/test_menu.c

Test 1: Compilation.
Result: PASS.

Test 2: Menu rendering.
Result: PASS.

Test 3: Title and instructions.
Result: PASS.

Test 4: Normal difficulty selection.
Expected: Movement interval of 0.20 seconds.
Result: PASS.

Test 5: Hard difficulty selection.
Expected: Movement interval of 0.12 seconds.
Result: PASS.

Test 6: Window closing.
Result: PASS.

Conclusion:
All 6 tests passed successfully.


4. Snake Mechanics - Issue #10

Tester: Student 1 (Corina)
Test file: tests/test_snake.c

Test 1: Snake initialization.
Expected: Initial length of 3, capacity of 4 and correct starting position.
Result: PASS.

Test 2: Snake movement.
Expected: Head moves one cell and body segments follow.
Result: PASS.

Test 3: Direction changes and reversal prevention.
Expected: Valid directions are accepted and opposite directions are rejected.
Result: PASS.

Test 4: Snake growth and dynamic memory allocation.
Expected: Length increases and capacity doubles when required.
Result: PASS.

Test 5: Wall collision detection.
Expected: Positions outside the board are detected.
Result: PASS.

Test 6: Self-collision detection.
Expected: Collision between the head and body is detected.
Result: PASS.

Conclusion:
All 6 test groups passed successfully.

Memory management:
- malloc() allocates the initial segment array.
- realloc() increases the array capacity.
- A temporary pointer preserves the original allocation if realloc() fails.
- free() releases allocated memory.
- The segment pointer is reset to NULL after destruction.

Final sanitizer verification:

All 6 test groups passed under AddressSanitizer and UndefinedBehaviorSanitizer.

No memory-access errors or undefined behaviour were reported.


5. Food Generation - Issue #13

Tester: Student 2 (Zlata)
Test file: tests/test_food.c

Test 1: Occupied cell detection.
Expected: Returns 1.
Result: PASS.

Test 2: Empty cell detection.
Expected: Returns 0.
Result: PASS.

Test 3: Random food generation.
Expected: Food appears inside the board and outside the snake.
Observed: All 100 generated positions were valid.
Result: PASS.

Test 4: Almost full board.
Expected: Food appears in the only available cell.
Result: PASS.

Test 5: Completely full board.
Expected: Returns 0 and deactivates food.
Result: PASS.

Conclusion:
All 5 automated tests passed successfully.

Memory management:
The food generation module does not directly allocate dynamic memory.

The test program allocates and releases its snake segment array.

Memory testing:
- All 5 tests passed under AddressSanitizer.
- No memory-access errors were reported.
- No memory leaks were detected by the macOS leaks tool during the food module tests.


6. Game Screens - Issue #15

Tester: Student 2 (Zlata)
Test file: tests/test_ui.c

Test 1: Normal game board.
Expected: Grid and score are displayed correctly.
Result: PASS.

Test 2: Pause screen.
Expected: Pause message and instructions are displayed.
Result: PASS.

Test 3: Game Over screen.
Expected: Game Over message and scores are displayed.
Result: PASS.

Test 4: Victory screen.
Expected: Victory message and scores are displayed.
Result: PASS.

Test 5: Screen switching.
Expected: Screens change without crashes.
Result: PASS.

Test 6: Window closing.
Expected: Application closes successfully.
Result: PASS.

Conclusion:
All 6 tests passed successfully.

Memory management:
The UI module does not directly allocate dynamic memory.
Graphical resources are released when the test window closes.


7. Movement Timing and Speed Progression - Issue #17

Tester: Student 2 (Zlata)
Test file: tests/test_timing.c

Test 1: Normal difficulty.
Expected: Movement interval of 0.20 seconds.
Result: PASS.

Test 2: Hard difficulty.
Expected: Movement interval of 0.12 seconds.
Result: PASS.

Test 3: Time-controlled movement.
Expected: Movement occurs when the required interval is reached.
Result: PASS.

Test 4: Speed progression.
Expected: Movement interval decreases after five collected foods.
Result: PASS.

Test 5: Minimum movement interval.
Expected: Movement interval does not decrease below 0.07 seconds.
Result: PASS.

Test 6: Pause behaviour.
Expected: Movement timer does not advance while paused.
Result: PASS.

Test 7: Movement timer reset.
Expected: Timer returns to zero.
Result: PASS.

Conclusion:
All 7 automated tests passed successfully.

Memory management:
The timing module does not directly allocate dynamic memory.
GameState is accessed through a pointer.


8. Complete Gameplay Integration - Issue #19

Tester: Student 2 (Zlata)
Test file: tests/test_game.c

Test 1: Game creation.
Expected: GameState is allocated and initialized in MENU state.
Observed: Game created successfully.
Result: PASS.

Test 2: Difficulty selection.
Expected: Correct movement intervals for Normal and Hard modes.
Observed: Both movement intervals were correct.
Result: PASS.

Test 3: Automatic timed movement.
Expected: Snake moves only after the required interval.
Observed: Snake moved after sufficient time elapsed.
Result: PASS.

Test 4: Food consumption, scoring and growth.
Expected: Score and snake length increase by one, and the previous tail position is preserved.
Observed: All conditions were satisfied.
Result: PASS.

Test 5: Wall collision and Game Over.
Expected: Game enters GAME_OVER state.
Observed: Correct state transition.
Result: PASS.

Test 6: Self-collision and Game Over.
Expected: Collision with the snake body ends the game.
Observed: Correct state transition.
Result: PASS.

Test 7: Vacating-tail exception.
Expected: Snake can move into the previous tail position when the tail moves away.
Observed: Snake continued moving without a collision.
Result: PASS.

Test 8: Pause and resume.
Expected: Snake remains stationary while paused and moves after resuming.
Observed: Both conditions were satisfied.
Result: PASS.

Test 9: Integrated speed progression.
Expected: Movement interval decreases after the fifth collected food.
Observed: Correct movement interval.
Result: PASS.

Test 10: Full-board victory.
Expected: Collecting the final food fills all 400 cells and activates the WON state.
Observed: Snake reached 400 segments, food was deactivated and the game entered WON state.
Result: PASS.

Test 11: Repeated restarts.
Expected: Snake length, capacity, score and game status reset correctly.
Observed: All 100 restart cycles completed successfully.
Result: PASS.

Test 12: Multiple movement steps per frame.
Expected: A frame lasting 0.65 seconds produces three movement steps at the Normal movement interval.
Observed: Snake moved three cells.
Result: PASS.

Conclusion:
All 12 automated gameplay integration tests passed successfully.

The tests use the actual gameplay implementation.

Rare gameplay situations were reproduced by preparing specific game states and executing game_update().


9. Complete Game Memory Management

The game uses the following dynamic memory operations:

- calloc() for allocating GameState.
- malloc() for allocating snake segments.
- realloc() for increasing snake capacity.
- free() for releasing allocated memory.

Memory allocation failures are checked before allocated memory is accessed.

Snake memory is released before restarting the game.

Snake memory and GameState are released when the game terminates.

AddressSanitizer verification:
PASS.

UndefinedBehaviorSanitizer verification:
PASS.

Repeated allocation, growth and restart testing:
PASS - 100 restart cycles.

Memory-Leak Verification

Tester: Student 2 (Zlata)
Date: 16 December 2026
Operating system: macOS 15.8.1
Architecture: X86-64
Analysis tool: /usr/bin/leaks
Test executable: test_game

Command executed:

(cd build/test-run && leaks --atExit -- ../test_game)

Observed output:

Running game integration tests...

PASS: Game creation
PASS: Difficulty selection
PASS: Automatic timed movement
PASS: Food consumption, scoring and growth
PASS: Wall collision and game over
PASS: Self collision and game over
PASS: Vacating tail exception
PASS: Pause and resume
PASS: Integrated speed progression
PASS: Full-board victory
PASS: 100 repeated restarts
PASS: Multiple movement steps per frame

All 12 integration tests passed!

Memory analysis output:

Process 56896: 828 nodes malloced for 75 KB
Process 56896: 0 leaks for 0 total leaked bytes.

Final memory-leak result:
PASS.

Number of detected memory leaks: 0.
Total leaked memory: 0 bytes.

Conclusion:

No memory-access errors, undefined behaviour or memory leaks were detected during the executed gameplay integration tests.

These results apply to the tested execution paths.


10. Manual Gameplay Verification

Tester: Student 2 (Zlata)

Manual gameplay testing was performed using the graphical application.

The manual testing checklist includes:

- Application launch.
- Start menu.
- Normal difficulty selection.
- Hard difficulty selection.
- Automatic snake movement.
- Arrow key controls.
- WASD controls.
- Opposite-direction prevention.
- Rapid direction changes.
- Food consumption.
- Snake growth.
- Score display.
- Pause and resume.
- Game Over screen.
- Game restart.
- Return to main menu.
- Application closing.
- High-score persistence across game sessions.

Manual gameplay testing was completed.

Individual manual test observations were not recorded separately.


11. Final Build Verification

Date: 16 December 2026
Branch: main
Merge commit tested: 499c1c2
Pull request: #22

Commands executed:

make clean
make
make run

Observed results:

- Previous build files removed successfully.
- Project compiled successfully.
- No compiler errors or warnings were reported.
- Raylib 5.5 initialized successfully.
- OpenGL initialized successfully.
- Game window opened successfully.
- Window dimensions: 500 x 550 pixels.
- Target frame rate: 60 FPS.
- Graphical resources were unloaded when closing the game.
- Application closed successfully.

Result: PASS.


12. GitHub Collaboration Verification

The project was developed using individual feature branches, GitHub issues, commits and pull requests.

The final verification branch was successfully reviewed and merged into the main branch through pull request #22.

At the time of final build verification, the local main branch was synchronized with origin/main and the working tree was clean.

Git contribution verification:

Student 1 - Corina (paramluv):
8 non-merge commits.
18 merge commits.

Student 2 - Zlata (Zlata and cZlata):
12 non-merge commits.
2 merge commits.

These statistics were recorded before the final documentation update.

Both students contributed meaningful development work and participated in project integration.


13. Final Test Summary

High-score module: 9/9 passed.
Start menu module: 6/6 passed.
Snake mechanics: 6/6 test groups passed.
Food generation: 5/5 passed.
Game screens: 6/6 passed.
Movement timing: 7/7 passed.
Gameplay integration: 12/12 passed.

Total: 51 successful tests and test groups.

Final automated integration testing:
12/12 passed.

AddressSanitizer:
No memory-access errors reported.

UndefinedBehaviorSanitizer:
No undefined behaviour reported.

Repeated restart testing:
100/100 successful restart cycles.

Memory-leak verification:
PASS - 0 leaks for 0 total leaked bytes.

Manual gameplay verification:
Completed.

Final compilation:
PASS.

Final application launch and termination:
PASS.


14. Final Conclusion

All documented module tests and automated gameplay integration tests passed successfully.

The automated tests confirm correct snake movement, growth, collision detection, food generation, scoring, difficulty selection, speed progression, pause behaviour, restart functionality and full-board victory.

No memory-access errors or undefined behaviour were reported during the executed sanitizer tests.

No memory leaks were detected during the gameplay integration tests.

All 100 repeated restart cycles completed successfully.

Manual gameplay testing was completed.

The final application was successfully compiled and executed.

Both students contributed to the development, testing and integration of the project.

The project is ready for submission.