/*

Exercise 163: 
	Platform Abstraction Using Conditional Compilation
Difficulty: 
	Advanced
Concepts: 
	Conditional compilation, platform abstraction layer (PAL), target selection, hardware-independent APIs and portable firmware.

1. Objective
	Develop a platform-independent LED control application that uses the same application code for two different targets:
		- PC Host — simulated hardware.
		- STM32F407 — register-level hardware control.
	Select the target platform during compilation without modifying the application code.

*/

