# Exercise 236: Capstone: Calibrated ADC processing pipeline

## Question
Implement a modular 12-bit ADC pipeline: convert to mV, apply ppm calibration and offset, filter using Q16 alpha=1/4 and detect upper threshold. Reject invalid raw samples transactionally.

## Explanation
All ADC processing uses widened integer arithmetic. Valid samples update filter state; invalid samples preserve both state and output. Alarm uses the filtered value and is not latched.

## Build and run
From this directory: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -lm -o exercise` then `./exercise`. See `output.txt` for captured output. For compiler inspection tasks, see the day verification script.
