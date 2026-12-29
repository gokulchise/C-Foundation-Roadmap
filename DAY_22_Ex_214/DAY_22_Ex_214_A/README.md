# Exercise 214: Reproducible fuzz testing of a bounded parser

Objective: Exercise a bounded frame parser with deterministic pseudorandom data, valid generated packets, and an independent acceptance oracle.

Explanation: Use a recorded seed to reproduce failures. This is a finite randomized test, not proof of absence of memory errors.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Actual output:
```text
Seed=0xC0FFEE Trials=20000 Accepted=2000
Parser oracle and output preservation: PASS
```
