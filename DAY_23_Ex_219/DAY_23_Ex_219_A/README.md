# Exercise 219: Constant folding and dead branches

## Question
Compare -O0 and -O2 assembly of a function with a constant expression and disabled branch. Verify output 42.

## Explanation
The optimizer may fold constant expressions and remove unreachable branches. The compiler may already do this at -O0.

## Build and run
From this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -lm -o exercise` then `./exercise`. See `output.txt` for captured output. For compiler inspection tasks, see the day verification script.
