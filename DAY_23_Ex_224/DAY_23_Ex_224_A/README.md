# Exercise 224: ELF sections and memory-size inspection

## Question
Create initialized writable, zero-initialized and const objects. Inspect executable sections and symbols with size, nm and readelf.

## Explanation
Typically .data holds initialized writable objects, .bss holds zero-initialized objects and .rodata holds read-only constants. Host ELF layout is not a target MCU memory map.

## Build and run
From this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -lm -o exercise` then `./exercise`. See `output.txt` for captured output. For compiler inspection tasks, see the day verification script.
