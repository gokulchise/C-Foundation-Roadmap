# Exercise 217: Translation pipeline and preprocessing

## Question
Define a sample scaling macro. Inspect preprocessed C, assembly, object and linked executable. Verify scaling of 125 by 4.

## Explanation
The preprocessor expands macros; compilation emits assembly, assembly becomes an object, and linking resolves external symbols.

## Build and run
From this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -lm -o exercise` then `./exercise`. See `output.txt` for captured output. For compiler inspection tasks, see the day verification script.
