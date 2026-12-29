# Exercise 233: Signed piecewise-linear interpolation

## Question
Interpolate signed int32_t y values across strictly increasing int32_t x knots. Reject invalid table or out-of-range x. Round toward zero in segment delta.

## Explanation
Use unsigned 64-bit magnitudes for full int32_t differences; their product fits uint64_t. Restore sign after division and add to the lower endpoint.

## Build and run
From this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -lm -o exercise` then `./exercise`. See `output.txt` for captured output. For compiler inspection tasks, see the day verification script.
