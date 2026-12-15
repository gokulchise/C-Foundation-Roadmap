Exercise 117: C Program Memory Layout

Concepts: .text, .rodata, .data, .bss, stack, heap and memory addresses.

1. Objective
Write a C program to demonstrate different memory regions by declaring various types of variables and examining their values, addresses, sizes and expected memory sections.

2. Input
int32_t global_initialized = 100;
int32_t global_uninitialized;

static int32_t static_initialized = 200;
static int32_t static_uninitialized;

const int32_t global_constant = 300;

- Inside main():
int32_t local_variable = 400;
static int32_t local_static = 500;

int32_t *heap_variable = malloc(sizeof(int32_t));

Assign "600" to the dynamically allocated integer after validating the allocation.

3. Programming requirements
- Implement the following functions:
void Memory_PrintInfo(const char *name,
                      const void *address,
                      size_t size,
                      const char *region);

void Memory_Demonstrate(void);

Conditions:
- Declare initialized and uninitialized global variables.
- Declare static variables and global constants.
- Demonstrate automatic local variables.
- Allocate memory using malloc().
- Validate allocation before accessing memory.
- Print object addresses using %p.
- Print object sizes using sizeof().
- Release allocated memory using free().
- Inspect executable memory sections using GCC tools.

4. Memory layout concept

    Typical C program memory layout 

    .text       ->  Executable instructions 
    .rodata     ->  Read-only constants
    .data       ->  Initialized static-storage variables 
    .bss        ->  Zero-initialized static-storage variables 
    Heap        ->  Dynamically allocated memory 
    Stack       -> Automatic variables and function frames 

    Conceptual organization - not physical address order 

5. Expected output
--- C Program Memory Layout ---

Variable                 Value   Size    Region
-------------------------------------------------
Global Initialized       100     4 B     .data
Global Uninitialized     0       4 B     .bss
Static Initialized       200     4 B     .data
Static Uninitialized     0       4 B     .bss
Global Constant          300     4 B     .rodata
Local Variable           400     4 B     Stack
Local Static             500     4 B     .data
Heap Variable            600     4 B     Heap

--- Memory Address Information ---

Global Initialized : <address>
Global Constant    : <address>
Local Variable     : <address>
Heap Variable      : <address>

--- Verification ---

Zero Initialization Test : PASSED
Memory Allocation Test   : PASSED
Memory Release           : COMPLETED

Memory Layout Status: COMPLETED

Actual addresses will vary between executions.

6. Expected memory classification
Declaration	                        Typical memory region
Initialized global variable	        .data
Uninitialized global variable	    .bss
Initialized static variable	        .data
Uninitialized static variable	    .bss
Global constant	                    .rodata
Automatic local variable	        Stack
Initialized local static variable	.data
malloc() allocation	                Heap
Function instructions	            .text

7. Hints
- Print an object address:
printf("Address: %p\n", (void *)&local_variable);

- Print object size:
printf("Size: %zu bytes\n", sizeof(local_variable));

- Inspect executable sections:
gcc -std=c11 -O0 -g ex117.c -o ex117

size ex117
nm -S ex117
objdump -h ex117

8. Practical embedded applications
Application	                Purpose
STM32 firmware	            Understand Flash and SRAM utilization
Linker scripts	            Control memory section placement
Startup code	            Initialize .data and .bss
Stack analysis	            Prevent stack overflow
Static allocation	        Improve memory predictability
Firmware optimization	    Reduce RAM consumption

Implementation assumption: 
    Use GCC C11 on a conventional 8-bit-byte platform. The memory regions shown are typical compiler and linker conventions, not mandatory placements defined by the C standard. Dynamic allocation is included for learning purposes.

Remember: 
    Variable scope does not determine memory placement by itself. Storage duration, initialization, compiler optimization and linker configuration also matter.
