# Exercise 211: Fault injection and cleanup-path testing

Objective: Simulate failures at every resource acquisition step and verify exact rollback and absence of resource leaks.

Explanation: A fake resource manager tracks live resources and release order; every failure point is tested separately.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Actual output:
```text
Failure stage -1: released=3, live=0
Failure stage 0: released=0, live=0
Failure stage 1: released=1, live=0
Failure stage 2: released=2, live=0
Every acquisition and cleanup path: PASS
```
