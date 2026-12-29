# Exercise 231: Q15 multiplication with rounding and saturation

## Question
Multiply signed Q15 operands, round to nearest with ties away from zero, saturate to int16_t. Test -1 × -1 and negative ties.

## Explanation
Q15 uses 15 fractional bits. Widen product, divide by 32768 with explicit signed rounding, then saturate.

## Build and run
From this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -lm -o exercise` then `./exercise`. See `output.txt` for captured output. For compiler inspection tasks, see the day verification script.
