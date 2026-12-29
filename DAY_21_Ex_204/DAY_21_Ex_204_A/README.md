# Exercise 204: Lifecycle and reverse-order cleanup

Objective: Initialize power, bus and sensor resources in order; release acquired resources in reverse order on failure or shutdown.

Explanation: Record successful acquisition count. Failure rollback releases only resources actually acquired.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Actual output:
```text
Acquire 0,1; fail 2; release 1,0
Reverse-order cleanup: PASS
```
