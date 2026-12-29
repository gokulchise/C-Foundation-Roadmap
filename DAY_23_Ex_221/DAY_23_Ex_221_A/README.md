# Exercise 221: Volatile accesses and register snapshots

## Question
Compare two volatile reads with a single snapshot followed by bit extraction. Inspect assembly.

## Explanation
Volatile reads are observable accesses. A snapshot ensures both derived fields use the same read value; volatile does not provide atomicity or synchronization.

## Build and run
From this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -lm -o exercise` then `./exercise`. See `output.txt` for captured output. For compiler inspection tasks, see the day verification script.
