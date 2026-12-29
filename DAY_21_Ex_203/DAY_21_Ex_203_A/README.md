# Exercise 203: Versioned interface and capability checks

Objective: Accept a driver operations table only when ABI version, capability bits and required function pointers match.

Explanation: Version and capability checks make interface compatibility explicit. This example validates a typed in-process structure, not arbitrary binary plugins.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Actual output:
```text
Version/capability/callback checks: PASS
```
