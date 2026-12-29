# Exercise 223: Stack usage and scratch-buffer ownership

## Question
Implement a bounded transformation using a caller-owned scratch buffer. Reject insufficient capacity before writing. Compare with local-buffer version using GCC stack-usage reports.

## Explanation
Caller-owned storage moves buffer lifetime and ownership to the caller; it can live in static storage instead of on the stack.

## Build and run
From this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -lm -o exercise` then `./exercise`. See `output.txt` for captured output. For compiler inspection tasks, see the day verification script.
