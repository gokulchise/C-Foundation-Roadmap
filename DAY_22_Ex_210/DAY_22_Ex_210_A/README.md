# Exercise 210: State-transition matrix verification

Objective: Verify every combination of motor state and event against a specification matrix, including rejected events.

Explanation: Exercise all state/event pairs, independently specify expected next states and verify that output state is preserved for rejected events.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Actual output:
```text
12 state/event combinations and invalid inputs: PASS
```
