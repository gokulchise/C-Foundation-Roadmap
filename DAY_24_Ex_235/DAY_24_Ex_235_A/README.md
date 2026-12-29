# Exercise 235: Fractional-state integer low-pass filter

## Question
Implement a first-order low-pass filter with alpha=1/4 using Q16 fractional state. Initialize from first sample and handle negative inputs.

## Explanation
Keep internal fractional bits to reduce integer truncation loss. Use int64_t state and division instead of implementation-defined signed shifts. A residual below four Q16 units may remain.

## Build and run
From this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -lm -o exercise` then `./exercise`. See `output.txt` for captured output. For compiler inspection tasks, see the day verification script.
