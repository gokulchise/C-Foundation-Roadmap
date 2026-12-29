# Exercise 198: Opaque handles and encapsulated state

Objective: Implement a fixed-capacity opaque counter handle with create, increment, read and close APIs.

Explanation: The client sees only an incomplete type. A static pool avoids allocation; handles must not be used after close (a slot may be reused).

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Actual output:
```text
A=10
B=20
Pool capacity, overflow, lifecycle: PASS
```
