# Exercise 220: Loop optimization and invariant calculations

## Question
Compare a reference loop computing (sample+offset)*gain with a loop that hoists offset*gain. Test equivalent results.

## Explanation
Move loop-invariant work outside the loop; unsigned 32-bit arithmetic has modular semantics. Optimization is not guaranteed to improve execution time.

## Build and run
From this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -lm -o exercise` then `./exercise`. See `output.txt` for captured output. For compiler inspection tasks, see the day verification script.
