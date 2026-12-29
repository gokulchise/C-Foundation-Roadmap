# Exercise 225: Unused-section removal and linker maps

## Question
Build with and without -ffunction-sections -fdata-sections -Wl,--gc-sections. Compare symbol tables and map files.

## Explanation
Garbage collection removes unreferenced input sections when enabled; linker roots and KEEP rules affect retention.

## Build and run
From this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -lm -o exercise` then `./exercise`. See `output.txt` for captured output. For compiler inspection tasks, see the day verification script.
