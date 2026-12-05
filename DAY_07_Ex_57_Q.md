Exercise 57 — Storage Duration and Scope

Concepts: Automatic variables, static variables, scope, lifetime and value persistence.

1. Objective
Write a C program to demonstrate the difference between automatic local variables and static local variables across multiple function calls.

2. Input
Declare the following variables inside a function:
uint8_t auto_count = 0U;

static uint8_t static_count = 0U;

3. Programming requirements
- Implement the following function:
void Tick(void);

Conditions:
- Declare both variables inside Tick().
- Increment both counters during every function call.
- Print both counter values.
- Call Tick() three times from main().
- Do not use global variables.

4. Expected output

Function Call 1:
Automatic Counter : 1
Static Counter    : 1

Function Call 2:
Automatic Counter : 1
Static Counter    : 2

Function Call 3:
Automatic Counter : 1
Static Counter    : 3

Parameter	                    Automatic local	                            Static local
Initialization	                Every time execution reaches declaration	Once
Scope	                        Local block	                                Local block
Lifetime	                    Block execution	                            Entire program
Value persistence across calls	No	                                        Yes
Typical memory location	        Stack or register	                        Static storage

6. Hints
- Increment the counters:
auto_count++;
static_count++;

- Call the function multiple times:
Tick();
Tick();
Tick();

Practical embedded applications: 
    Function call counters, software timers, debounce counters, state machines and periodic task execution.

Remember: 
    A static local variable retains its value across function calls while remaining accessible only within its declared scope.


7. Memory representation:
    
    "Typical RAM layout" 
    ____________________
        Stack 
    Automatic variables         -----> auto_count (Temporary lifetime)
    ____________________
        Free RAM 
    ____________________        
        Heap 
    Dynamic allocation 
    ____________________    
        .bss 
    Zero-initialized data       -----> static_count (Entire program lifetime)
    ____________________    
        .data 
    Initialized data 
    ____________________
    
- Typical embedded MCU memory organization. 
- Actual placement depends on the compiler, optimization and linker configuration. 

Your task: 
    Write the complete C program implementing Tick() and demonstrate both variable types.
