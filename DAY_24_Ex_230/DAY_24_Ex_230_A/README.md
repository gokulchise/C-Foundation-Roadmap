# Exercise 230: Checked rounding and integer quantization

## Question
Round finite double measurements to int32_t with half-away-from-zero ties. Reject overflow, NaN, infinity and NULL output; preserve output on failure.

## Explanation
Round first, check representable range, then cast. A floating-to-integer cast outside range has undefined behavior.

## Build and run
From this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -lm -o exercise` then `./exercise`. See `output.txt` for captured output. For compiler inspection tasks, see the day verification script.
