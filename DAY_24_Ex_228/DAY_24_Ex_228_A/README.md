# Exercise 228: Absolute and relative comparison of sensor values

## Question
Implement a finite-number comparison using absolute and relative tolerances. Test near zero, large values and invalid inputs.

## Explanation
Absolute tolerance handles near-zero values; relative tolerance handles large magnitudes. Normalize before subtraction to avoid overflow for extreme finite values.

## Build and run
From this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -lm -o exercise` then `./exercise`. See `output.txt` for captured output. For compiler inspection tasks, see the day verification script.
