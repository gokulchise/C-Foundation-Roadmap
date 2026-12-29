# Exercise 234: Streaming mean and variance using Welford updates

## Question
Compute streaming mean and sample variance without storing all readings. Reject nonfinite input and nonfinite update intermediates.

## Explanation
Welford updates mean and M2 in one pass; sample variance is M2/(n-1). Use checked candidate state before commit.

## Build and run
From this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -lm -o exercise` then `./exercise`. See `output.txt` for captured output. For compiler inspection tasks, see the day verification script.
