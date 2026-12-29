# Exercise 202: Configuration validation and commit

Objective: Validate interval, channel and threshold fields before replacing active configuration.

Explanation: Copy the proposed configuration, validate every field, then commit in a single assignment (single-threaded).

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Actual output:
```text
Interval=200 ms Channel=2
Transactional configuration: PASS
```
