# Exercise 222: Inline functions and call-site inspection

## Question
Use a static inline function to extract an 8-bit register field. Compare assembly at -O0 and -O2.

## Explanation
Inline is not a guarantee of inlining. Inspect generated assembly to see whether an actual call remains.

## Build and run
From this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -lm -o exercise` then `./exercise`. See `output.txt` for captured output. For compiler inspection tasks, see the day verification script.
