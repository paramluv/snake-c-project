SNAKE GAME - TESTING AND VERIFICATION REPORT

1. Testing Environment

Operating system: macOS
Programming language: C11
Compiler: Clang
Graphics library: Raylib
Development environment: Visual Studio Code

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

Complete game memory-leak verification:
Not yet confirmed.

Passing AddressSanitizer does not independently prove the absence of memory leaks.


10. Manual Gameplay Verification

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

Individual manual test results should be confirmed before final submission.


11. Final Test Summary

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
No memory-access errors reported during the executed tests.

UndefinedBehaviorSanitizer:
No undefined behaviour reported during the executed tests.

Repeated restart testing:
100/100 successful restart cycles.

Outstanding verification:
- Confirm complete game memory-leak testing results.
- Confirm individual manual gameplay results, including rapid direction changes.


12. Final Conclusion

All documented module tests and automated gameplay integration tests passed successfully.

The automated tests confirm correct snake movement, growth, collision detection, food generation, scoring, difficulty selection, speed progression, pause behaviour, restart functionality and full-board victory.

No memory-access errors or undefined behaviour were reported during the executed sanitizer tests.

The remaining manual and memory-leak verification results must be recorded separately before final submission.