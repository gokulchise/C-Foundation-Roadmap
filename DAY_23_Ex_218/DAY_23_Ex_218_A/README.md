# Exercise 218: External symbols and separate compilation

## Question
Create a calibration module with a public function, external constant and private helper. Inspect object symbols.

## Explanation
A header declares the API; a definition in one translation unit is resolved at link time. Static helper has internal linkage.

## Build and run
From this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -lm -o exercise` then `./exercise`. See `output.txt` for captured output. For compiler inspection tasks, see the day verification script.
