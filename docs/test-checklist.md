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