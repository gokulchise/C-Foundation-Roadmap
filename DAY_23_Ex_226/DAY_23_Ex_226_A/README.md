# Exercise 226: Capstone: Optimization-equivalent telemetry codec

## Question
Encode a sensor ID and 16-bit unsigned measurement in a bounded 5-byte frame [AA, id, high, low, XOR]. Decode and reject invalid checksum/length without modifying outputs. Compare outputs at -O0, -O2 and -Os.

## Explanation
Explicit byte encoding avoids struct layout and endianness assumptions. Build at multiple optimization levels and compare results.

## Build and run
From this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -lm -o exercise` then `./exercise`. See `output.txt` for captured output. For compiler inspection tasks, see the day verification script.
