Exercise 123: Stack Memory and Function Call Analysis

Concepts: Stack memory, function calls, stack frames, recursion, iteration and stack usage optimization.

1. Objective
Write a C program to analyze stack memory usage during nested function calls and compare recursive and iterative implementations of factorial calculation.

2. Input
uint32_t number = 5U;

- Declare automatic local variables inside three nested functions:
// Function_A 
uint32_t local_a = 100U;

// Function_B 
uint32_t local_b = 200U;

// Function_C 
uint32_t local_c = 300U;

3. Programming requirements
- Define the following status codes:
typedef enum
{
    STACK_SUCCESS,
    STACK_INVALID_INPUT,
    STACK_NULL_POINTER

} StackStatus_t;

- Implement the following functions:
void Function_A(void);

void Function_B(void);

void Function_C(void);

StackStatus_t Factorial_Recursive(
    uint32_t number,
    uint32_t *result);

StackStatus_t Factorial_Iterative(
    uint32_t number,
    uint32_t *result);

Conditions:
- Call functions in the sequence A → B → C.
- Print local variable addresses using %p.
- Display function entry and exit sequences.
- Implement recursive and iterative factorial calculations.
- Accept factorial inputs from 0 to 12.
- Reject inputs greater than 12 to prevent uint32_t overflow.
- Validate output pointers and preserve outputs on failure.
- Analyze stack usage using GCC compiler reports.
- Do not use dynamic memory allocation.

4. Stack memory concept

        A() called                  B() called              C() called 

                                                            Function_C 
                                    Function_B              Function_B 
        Function_A                  Functino_A              Function_A 
        main()                      main()                  main() 
        2 active calls              3 active calls          4 active calls 

Conceptual call stack without inlining. Function frames are released in reverse order: C → B → A.

5. Expected output
--- Stack Memory and Function Call Analysis ---

--- Nested Function Calls ---

Entering Function_A
Local A: 100 | Address: <address>

Entering Function_B
Local B: 200 | Address: <address>

Entering Function_C
Local C: 300 | Address: <address>

Exiting Function_C
Exiting Function_B
Exiting Function_A

--- Factorial Calculation ---

Input               : 5
Recursive Factorial : 120
Iterative Factorial : 120

--- Verification ---

Zero Factorial Test    : PASSED
Maximum Input Test     : PASSED
Invalid Input Test     : PASSED
NULL Pointer Test      : PASSED
Result Comparison Test : PASSED
Output Preservation    : PASSED

Stack Analysis Status: COMPLETED

6. Test cases
Input	                Expected result
0	                    1
1	                    1
5	                    120
10	                    3628800
12	                    479001600
13	                    INVALID_INPUT
UINT32_MAX	            INVALID_INPUT
NULL output pointer	    NULL_POINTER

7. Hints
- Recursive factorial formula:
                n! = n * (n-1)! 

- Base condition:
if (number <= 1U)
{
    return 1U;
}

Use a private recursive helper after validating the public API parameters.

- Iterative factorial:
uint32_t factorial = 1U;

for (uint32_t i = 2U; i <= number; ++i)
{
    factorial *= i;
}

- Generate stack usage report:
gcc -std=c11 -O0 -g -fno-inline \
    -fstack-usage -c ex123.c -o ex123.o

gcc ex123.o -o ex123

./ex123
cat ex123.su

Compare the compiler-reported stack usage of each function and estimate the maximum cumulative stack usage along the call chain.

8. Recursive vs. iterative comparison
Parameter	                                Recursive	                    Iterative
Time complexity	                            O(n)	                        O(n)
Stack space without recursion elimination	O(n)	                        O(1)
Function call overhead	                    Higher	                        Lower
Stack usage predictability	                Depends on recursion depth	    Generally better
Resource-constrained firmware	            Requires careful analysis	    Often preferable

9. Practical embedded applications
- STM32 stack size configuration.
- Nested function call analysis.
- Interrupt stack usage estimation.
- RTOS task stack optimization.
- Stack overflow prevention.

Implementation assumptions: 
    Use GCC C11 with optimization disabled for the initial analysis. Actual stack frame sizes depend on processor architecture, compiler options and optimization. Local variable addresses alone cannot reliably determine total stack consumption. Compiler stack-usage reports must also account for nested calls and recursion depth.

Remember: 
    In resource-constrained embedded systems, analyze worst-case stack consumption rather than only individual function stack sizes.
