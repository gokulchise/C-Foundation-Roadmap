# Exercise 229: Compensated summation and cancellation

## Question
Sum [1e16, 1, -1e16] using naive and Neumaier compensated summation. Compare accuracy.

## Explanation
The compensation tracks rounding error that would otherwise be lost when combining small and large magnitudes. Compile without fast-math reassociation.

## Build and run
From this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -lm -o exercise` then `./exercise`. See `output.txt` for captured output. For compiler inspection tasks, see the day verification script.
