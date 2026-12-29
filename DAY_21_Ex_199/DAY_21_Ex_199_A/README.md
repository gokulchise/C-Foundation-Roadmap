# Exercise 199: Dependency injection for a register bus

Objective: Implement a register driver using injected read/write functions and a mock register bus.

Explanation: The driver depends on a bus interface instead of physical I2C/SPI registers. Read errors prevent subsequent writes.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Actual output:
```text
Register=0xA4
Injected read failure and bit preservation: PASS
```
