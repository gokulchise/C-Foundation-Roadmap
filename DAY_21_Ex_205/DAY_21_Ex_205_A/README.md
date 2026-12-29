# Exercise 205: Injected clock and deterministic rate limiting

Objective: Use an injected clock to allow a diagnostic message immediately, then no more frequently than every 100 ms.

Explanation: Clock injection makes rollover and boundary behavior testable without delays; elapsed intervals must be less than a full counter revolution.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Actual output:
```text
First event accepted; next accepted after 100 ms across rollover
Injected clock boundary tests: PASS
```
