# Exercise 197: Public interfaces and separate compilation

Objective: Expose a bounded sensor conversion API in a header; keep implementation helpers private. Convert a 12-bit ADC reading to millivolts.

Explanation: The public header is the contract; static helpers have internal linkage. Invalid input leaves output untouched.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Actual output:
```text
ADC 2048 -> 1650 mV
API boundaries: PASS
```
