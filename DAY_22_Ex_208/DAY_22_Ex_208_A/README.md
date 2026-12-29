# Exercise 208: Table-driven boundary-value tests

Objective: Validate a signed temperature clamp using a table of input and expected values, including integer limits.

Explanation: A test vector table separates test data from execution. Boundary values immediately outside and inside each limit are particularly important.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Actual output:
```text
9 boundary-value cases: PASS
```
