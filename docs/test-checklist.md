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