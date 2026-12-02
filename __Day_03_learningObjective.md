Day 3: Functions in C.

Lesson 1: What is a function?
	A function is a named block of code that performs a specific task.
	
	- For example, imagine your firmware repeatedly needs to check whether a temperature exceeds a limit. 
	- Instead of writing the same condition in several places, you can create a function and call it 
	  whenever needed. 
	  
Imagine: 	
				main() [ Calls the function ] 
				  |
				  |
				checkTemperature() [ Performs the requested task ] 
				  |
				  |-->
				  | 	Returns a result [ For example, 1 = high temperature, 0 = normal ]
				  |<--
				  
Lesson 2: Your first function 

Study this program:
	
	#include <stdio.h>
	
	void displayMessage(void);
	
	int main(void) {
	
		displayMessage();
		
		return 0;
	
	}
	
	void displayMessage(void) {
	
		printf("Embedded C learning\n");
	
	}
	
There are three important parts:
	1. Function declaration: "void displayMessage(void);" tells the compiler about the function before it is called. 
	2. Function call: "displayMessage();" requests that the function execute. 
	3. Function definition: The final block contains the statements the function performs. 
	
- Here, "void" before the function name means it does not return a value. 
- The "void" inside the parentheses means it takes no parameters. 
				 