# Exercise 166 — Compile-Time Configurable Industrial Firmware Framework
Host-only C11 simulation. Compile all five C translation units with the same flags:
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Werror main.c app.c driver.c logger.c fault.c -o ex166`
Run `./ex166`. Temperature values are tenths of a degree C. A value above 80.0 C latches an overtemperature fault; simulated reinitialization clears it. No actual heater, relay or hardware safety functions are implemented. The optional logger uses standard variadic macros; telemetry simulates UART with console output. Build overrides use -DFEATURE_*=0 or 1; invalid dependencies are rejected.
