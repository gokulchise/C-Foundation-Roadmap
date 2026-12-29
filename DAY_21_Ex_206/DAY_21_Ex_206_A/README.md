# Exercise 206: Capstone: Modular sensor service

Objective: Integrate a versioned injected sensor driver, validated configuration, lifecycle, clock-based sampling and diagnostic error tracking.

Explanation: Initialize once, poll using a deterministic clock, report failure without replacing the last good reading; stop releases the acquired driver.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Actual output:
```text
100 ms: sample=365 (0.1 C units)
200 ms: I/O error, last good sample retained
Recovery, configuration, lifecycle: PASS
```
