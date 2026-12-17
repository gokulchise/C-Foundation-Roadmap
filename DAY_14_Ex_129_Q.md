Exercise 129: Repeated Evaluation and Side Effects

Concepts: Macro side effects, repeated argument evaluation, undefined behavior, sequencing and safe inline functions.


1. Objective
Write a C program to demonstrate repeated argument evaluation in function-like macros and eliminate unwanted side effects using static inline functions.

2. Input
uint32_t value = 5U;

static uint32_t read_count = 0U;


- Define the following macros:
#define SQUARE(x) ((x) * (x))

#define MAX(a, b) (((a) > (b)) ? (a) : (b))

#define MIN(a, b) (((a) < (b)) ? (a) : (b))

#define CLAMP(x, low, high) \
    MIN(MAX((x), (low)), (high))


3. Programming requirements
- Implement the following functions:
uint32_t Sensor_Read(void);

static inline uint32_t Square_Safe(uint32_t x);

static inline uint32_t Max_Safe(
    uint32_t a, uint32_t b);

static inline uint32_t Min_Safe(
    uint32_t a, uint32_t b);

static inline uint32_t Clamp_Safe(
    uint32_t value, uint32_t low, uint32_t high);

void Macro_DemonstrateSideEffects(void);

void Macro_TestSafeFunctions(void);


Conditions:
- Sensor_Read() must increment read_count and return 75U.
- Demonstrate repeated evaluation using MAX(value++, 3U).
- Compare the result with Max_Safe(value++, 3U).
- Compare sensor read counts using macros and inline functions.
- Demonstrate single argument evaluation using safe inline functions.
- Explain why SQUARE(value++) causes undefined behavior without executing it.
- Verify results and side effects using assertions.
- Do not use dynamic memory allocation.

4. Repeated evaluation concept
- Consider the following expression with value = 5U.

- Macro approach
                MAX(value++, 3U)
                        |
                ((value++) > 3U) ? (value++) : 3U

                First evaluation
                        |
                5 > 3 → value = 6

                Second evaluation
                        |
                Return 6 → value = 7

                - Result: 6
                - Final value: 7
                - Incremented twice

- Inline function
                Max_Safe(value++, 3U)
                        |
                Arguments evaluated once

                Argument evaluation
                        |
                Pass 5 → value = 6

                Function calculation
                        |
                Return maximum of 5 and 3

                - Result: 5
                - Final value: 6
                - Incremented once

5. Expected output
--- Repeated Evaluation and Side Effects ---

--- Macro Side Effect Demonstration ---

Initial Value       : 5
Macro MAX Result    : 6
Value After Macro   : 7

Initial Value       : 5
Safe MAX Result     : 5
Value After Function: 6

--- Sensor Read Comparison ---

Macro MAX Result    : 75
Sensor Read Count   : 2

Safe MAX Result     : 75
Sensor Read Count   : 1

--- Safe Inline Functions ---

Square Result       : 25
Minimum Result      : 5
Maximum Result      : 10
Clamp Result        : 100

--- Verification ---

Repeated Evaluation Test : PASSED
Single Evaluation Test   : PASSED
Sensor Read Count Test   : PASSED
Safe Square Test         : PASSED
Safe Minimum Test        : PASSED
Safe Maximum Test        : PASSED
Safe Clamp Test          : PASSED

Side Effect Analysis Status: COMPLETED


6. Test cases
Operation	                    Result	    Side effect
MAX(value++, 3U)	            6	        Value becomes 7
Max_Safe(value++, 3U)	        5	        Value becomes 6
MAX(Sensor_Read(), 50U)	        75	        Two reads
Max_Safe(Sensor_Read(), 50U)	75	        One read
Square_Safe(value++)	        25	        Value becomes 6
Min_Safe(10U, 5U)	            5	        None
Clamp_Safe(150U, 10U, 100U)	    100	        None

Reset value to 5 and read_count to 0 before their respective independent tests.

7. Hints
- Safe inline function:
static inline uint32_t Square_Safe(uint32_t x)
{
    return x * x;
}


- Sensor read simulation:
uint32_t Sensor_Read(void)
{
    ++read_count;

    return 75U;
}


- Undefined behavior — do not execute:
SQUARE(value++)

// Expands into: 
((value++) * (value++))


The two modifications of the same variable are unsequenced, causing undefined behavior.

- Compile and execute:
gcc -std=c11 -Wall -Wextra -Wpedantic \
    -Wconversion -Wsequence-point \
    -fsanitize=undefined \
    ex129.c -o ex129

./ex129


8. Practical embedded applications
Application	                Risk of repeated evaluation
ADC register access	        Multiple hardware reads
UART receive register	    Unintended data consumption
FIFO buffer	                Multiple dequeue operations
Sensor driver	            Repeated sensor transactions
Event counter	            Unwanted increments
Status register	            Repeated read-to-clear operations

Time complexity: 
    O(1) per operation.
Auxiliary space: 
    O(1).
Implementation assumptions: 
    Arithmetic results fit within uint32_t, clamp limits are ordered correctly, and function arguments do not contain conflicting unsequenced side effects.

Remember: 
    Parentheses solve macro precedence problems. Inline functions prevent repeated argument evaluation within the function body. However, the inline keyword does not guarantee compiler inlining.
