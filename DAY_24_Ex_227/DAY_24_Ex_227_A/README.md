# Exercise 227: Floating-point precision and representable values

## Question
Inspect FLT_RADIX, FLT_MANT_DIG and DBL_MANT_DIG, print 0.1+0.2 and 0.3, compare equality and inspect nextafter(0.3, infinity).

## Explanation
Floating-point representations and evaluation rules vary by implementation. The exact comparison result shown is host-specific.

## Build and run
From this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -lm -o exercise` then `./exercise`. See `output.txt` for captured output. For compiler inspection tasks, see the day verification script.
