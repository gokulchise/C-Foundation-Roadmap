Exercise 166 — Capstone: Compile-Time Configurable Industrial Firmware Framework

Objective: 
	Integrate the advanced macro programming concepts from Day 17 into a configurable industrial temperature-monitoring and protection system.

1. Application requirements
	- Generate relay and active-LOW alarm drivers automatically.
	- Generate fault enumerations and descriptions using X-macros.
	- Enable or disable sensor, protection, UART, logging and telemetry features at compile time.
	- Detect invalid feature dependencies.
	- Latch an overtemperature fault above 80°C and switch the simulated relay OFF and alarm ON.
	- Preserve the fault until system reinitialization.