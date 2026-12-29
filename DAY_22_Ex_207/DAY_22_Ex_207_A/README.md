# Exercise 207: Always-on test harness and failure reporting

Objective: Implement a test harness that reports failures and exits nonzero, even when NDEBUG is defined.

Explanation: CHECK remains active in release builds. Unlike assert, it does not disappear with NDEBUG; do not use it for recoverable application errors.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Actual output:
```text
Three saturation checks: PASS
```

Run `sh negative_test.sh` to verify release-mode success and intentional failure with `NDEBUG`.
