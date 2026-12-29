# Exercise 200: Recording test doubles and call ordering

Objective: Verify that device startup performs reset, configuration and enable in order, stopping at the first failed operation.

Explanation: A recording fake captures calls and simulates failure at a selected step.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Actual output:
```text
RESET -> CONFIGURE -> ENABLE
All failure cutoffs: PASS
```
