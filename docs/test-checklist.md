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