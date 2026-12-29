Exercise 217 — Translation Pipeline and Preprocessing

Objective: 
	Understand the four stages involved in converting C source code into an executable.

	C source code 	[ main.c ] 
		|
	Preprocessing 	[ main.i ] 
		|
	Compilation 	[ main.s ] 
		|
	Assembly 		[ main.o ] 
		|
	Linking 		[ Executable ] 
	
Explanation: 
	Macro expansion occurs during preprocessing. The compiler generates assembly, the assembler generates object code, and the linker resolves symbols to create the executable.