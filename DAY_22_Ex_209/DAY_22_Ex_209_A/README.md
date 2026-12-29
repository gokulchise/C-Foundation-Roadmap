# Exercise 209: Exhaustive small-domain differential testing

Objective: Compare a saturating 8-bit addition implementation against an independent wider-integer reference for all possible inputs.

Explanation: Differential testing compares implementations. For two 8-bit operands, all 65,536 input pairs are affordable to test.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Actual output:
```text
65536 input pairs compared: PASS
```
