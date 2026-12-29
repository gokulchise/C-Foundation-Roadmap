# Exercise 232: Integer affine calibration using gain in ppm

## Question
Calibrate int32_t readings with signed gain in ppm and offset. Round ties away from zero, reject output overflow and NULL.

## Explanation
Use int64_t for the product of int32_t operands. The gain represents actual multiplier times one million.

## Build and run
From this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -lm -o exercise` then `./exercise`. See `output.txt` for captured output. For compiler inspection tasks, see the day verification script.
