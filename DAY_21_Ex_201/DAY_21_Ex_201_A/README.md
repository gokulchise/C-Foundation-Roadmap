# Exercise 201: Layered error translation and diagnostics

Objective: Translate bus timeout/NACK errors into service-level status while recording the original cause.

Explanation: Return a stable public status; preserve low-level details in a diagnostic structure for troubleshooting.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Actual output:
```text
SERVICE_UNAVAILABLE; cause=BUS_TIMEOUT
Error mapping and diagnostic retention: PASS
```
