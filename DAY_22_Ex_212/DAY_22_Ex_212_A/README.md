# Exercise 212: Guard bytes and bounded encoder tests

Objective: Encode a fixed four-byte packet only when enough space is available; verify guard bytes and output preservation at every buffer capacity.

Explanation: Place canary bytes before and after the output region and compare the full buffer to its original contents on rejection.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Actual output:
```text
AA 12 34 8C
All 9 capacities and guard bytes: PASS
```
