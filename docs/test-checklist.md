High-score module

Tester: Student 2 (Zlata)

Environment: macOS, Clang, C11

Testing method: Automated assertions in `tests/test_score.c`.

| Missing file | Returns 0 | PASS |
| Save and load | Returns saved score | PASS |
| Update score | Returns updated score | PASS |
| Invalid text | Returns 0 | PASS |
| Negative score | Returns 0 | PASS |
| Empty file | Returns 0 | PASS |
| Mixed characters | Returns 0 | PASS |
| Integer overflow | Returns 0 | PASS |
| Reject negative saving | Preserves previous score | PASS |

Result: All 9 automated tests passed successfully.

Remaining work: Integrate the high-score module with the game state and verify persistence across complete game sessions.
Start menu and difficulty selection (Issue #5)

| Compilation | No compilation errors | PASS |
| Menu rendering | Menu window opens | PASS |
| Title and instructions | All elements visible | PASS |
| Normal difficulty | 0.20 seconds | PASS |
| Hard difficulty | 0.12 seconds | PASS |
| Window closing | Window closes successfully | PASS |

Environment: macOS, Clang, Raylib.

Remaining integration:
- Connect difficulty selection to the game state.
- Apply the selected movement interval during gameplay.
- Verify the controls during actual gameplay.

Tester: Student 1 (Corina)

Environment: macOS, Clang, C11

Snake mechanics — Issue #10
Test results
- Snake initialization: PASS
- Snake movement: PASS
- Direction changes and reversal prevention: PASS
- Snake growth and dynamic memory allocation: PASS
- Wall collision detection: PASS
- Self-collision detection: PASS
Result: 6/6 test groups passed.
Memory management
- Dynamic memory allocated using malloc().
- realloc() used to increase snake capacity.
- Original allocation preserved if realloc() fails.
- Memory released using free().
- Snake pointers reset after destruction.
- AddressSanitizer tests completed without reported memory-access errors.
- Leak detection unavailable on the current macOS environment.
Remaining integration
- Connect snake movement to the game loop.
- Connect wall and self-collision detection to game-over handling.
- Connect snake growth to food consumption.
- Verify movement and direction handling during gameplay.
- Test repeated game restarts and memory cleanup.
Food Generation Tests — Issue #13

Test environment:macOS, Clang, Raylib  
Test file:`tests/test_food.c`

| Occupied cell detection | Returns 1 | Returned 1 | PASS |
| Empty cell detection | Returns 0 | Returned 0 | PASS |
| Random food generation | Food appears within the board and outside the snake | All 100 generations were valid | PASS |
| Almost full board | Food appears in the only available cell | Correct position generated | PASS |
| Completely full board | Returns 0 and deactivates food | Returned 0, food inactive | PASS |

Conclusion
All five food generation tests passed successfully. The food generation module correctly detects occupied cells, generates valid food positions and identifies when the entire board is occupied.

Remaining work
Integrate food generation with snake movement, growth, scoring and the winning game state.

Food Generation Module — Issue #13

Memory management
- The food generation module does not allocate dynamic memory.
- Snake and Food structures are accessed through pointers.
- The test program allocates the segment array using `malloc()`.
- Allocation failure is checked before accessing memory.
- Allocated memory is released using `free()`.
- The pointer is reset to `NULL` after deallocation.

Memory testing
Tools:AddressSanitizer and macOS leaks.

Results:
- All five functional tests passed under AddressSanitizer.
- No memory access errors were reported.
- No memory leaks were detected by the macOS leaks tool.

Conclusion
No memory management problems were detected during the executed food generation tests.
Game Screens Module

Testing environment
- Operating system: macOS
- Compiler: Clang
- Graphics library: Raylib
- Window dimensions: 500 × 550 pixels

Test results
| Normal game board | Grid and score are displayed correctly | PASS |
| Pause screen | Pause message and instructions are displayed | PASS |
| Game over screen | Game over message and scores are displayed | PASS |
| Victory screen | Victory message and scores are displayed | PASS |
| Screen switching | Screens change without crashes | PASS |
| Window closing | Application closes successfully | PASS |

Memory management
- The UI module does not directly allocate dynamic memory.
- Screen rendering is separated from game logic.
- Graphical resources are released when the test window is closed.

Remaining integration
- Connect the pause screen to the actual game state.
- Display the game over screen when a collision occurs.
- Display the victory screen when the board is completely occupied.
- Connect restart and resume controls to the game logic.
Movement timing and speed progression — Issue #17

Test results
- Normal difficulty (0.20 seconds): PASS
- Hard difficulty (0.12 seconds): PASS
- Time-controlled movement: PASS
- Speed progression after five foods: PASS
- Minimum movement interval (0.07 seconds): PASS
- Pause behaviour: PASS
- Movement timer reset: PASS

Result:7/7 tests passed.

Memory management
- The timing module does not perform dynamic memory allocation.
- GameState is accessed through a pointer.
- No additional memory needs to be released by the timing module.

Remaining integration
- Connect movement timing to the main game loop.
- Use Raylib's GetFrameTime() to obtain elapsed time.
- Update the movement interval after food consumption.
- Verify movement timing during actual gameplay, including pause and restart.
- Handle multiple movement steps when a frame takes unusually long.
