Exercise 128: Function-Like Macros and Operator Precedence

Concepts: Function-like macros, macro parameters, operator precedence, parenthesization and macro expansion.


1. Objective
Write a C program to implement arithmetic operations using function-like macros and demonstrate how incorrect parenthesization produces unexpected results.

2. Input
uint32_t a = 10U;
uint32_t b = 5U;
uint32_t c = 2U;


- Define the following intentionally incorrect macros:
#define BAD_SQUARE(x) x * x
#define BAD_ADD(a, b) a + b
#define BAD_MULTIPLY(a, b) a * b


3. Programming requirements
- Implement correctly parenthesized versions of the following macros:
SQUARE(x)
ADD(a, b)
SUBTRACT(a, b)
MULTIPLY(a, b)
MIN(a, b)
MAX(a, b)
CLAMP(value, min, max)


- Implement the following functions:
void Macro_DemonstratePrecedence(void);

void Macro_TestArithmetic(void);

void Macro_TestClamp(void);


Conditions:
- Parenthesize every macro parameter.
- Parenthesize the entire macro replacement expression.
- Compare incorrect and corrected macro results.
- Test macros with arithmetic expressions as arguments.
- Test nested macro calls.
- Implement minimum, maximum and clamping operations.
- Verify results using assertions.
- Do not pass arguments containing side effects such as i++.
- Do not use dynamic memory allocation.

4. Operator precedence concept
- Consider the expression:
BAD_SQUARE(3U + 2U)

- Incorrect macro:
    x * x           ->  3 + 2 * 3 + 2       -> 3 + 6 + 2    -> 11 (Incorrect result)

- Correct macro:
    ((x) * (x))     ->  (3 + 2) * (3 + 2)   -> 5 * 5        -> 25 (Correct result)

5. Expected output
--- Function-Like Macros and Operator Precedence ---

--- Operator Precedence Demonstration ---

BAD_SQUARE(3 + 2)       : 11
SQUARE(3 + 2)           : 25

BAD_ADD(10, 5) * 2      : 20
ADD(10, 5) * 2          : 30

BAD_MULTIPLY(2 + 3, 4)  : 14
MULTIPLY(2 + 3, 4)      : 20

--- Arithmetic Operations ---

Addition       : 15
Subtraction    : 5
Multiplication : 50
Square         : 100
Minimum        : 5
Maximum        : 10

--- Clamp Operations ---

CLAMP(5, 10, 100)   : 10
CLAMP(50, 10, 100)  : 50
CLAMP(150, 10, 100) : 100

--- Verification ---

Arithmetic Test          : PASSED
Operator Precedence Test : PASSED
Nested Macro Test        : PASSED
Minimum/Maximum Test     : PASSED
Clamp Boundary Test      : PASSED

Function-Like Macro Status: COMPLETED


6. Test cases
Expression	                        Expected result
SQUARE(3U + 2U)	                    25
ADD(10U, 5U) * 2U	                30
SUBTRACT(10U, 3U + 2U)	            5
MULTIPLY(2U + 3U, 4U)	            20
SQUARE(ADD(2U, 3U))	                25
MIN(10U, 5U)	                    5
MAX(10U, 5U)	                    10
CLAMP(5U, 10U, 100U)	            10
CLAMP(10U, 10U, 100U)	            10
CLAMP(100U, 10U, 100U)	            100
CLAMP(150U, 10U, 100U)	            100

7. Hints
- Correct square macro:
#define SQUARE(x) ((x) * (x))


- Correct addition macro:
#define ADD(a, b) ((a) + (b))


- Minimum macro:
#define MIN(a, b) (((a) < (b)) ? (a) : (b))


Implement CLAMP() using conditional operators or nested MIN() and MAX() macros.

- Inspect macro expansion:
gcc -std=c11 -E -P ex128.c -o ex128.i


- Compile and execute:
gcc -std=c11 -Wall -Wextra -Wpedantic \
    ex128.c -o ex128

./ex128


8. Practical embedded applications
Macro	            Application
SQUARE()	        Signal processing
ADD()	            Sensor offset calculation
MULTIPLY()	        Fixed-point scaling
MIN()	            Current limiting
MAX()	            Peak sensor measurement
CLAMP()	            PWM duty cycle and motor speed limiting

Time complexity: 
    O(1) per operation.
Auxiliary space: 
    O(1).

Implementation assumptions: 
    Use unsigned integer operands with representable arithmetic results, nonnegative subtraction results and valid clamp limits (min <= max). Overflow protection and repeated argument evaluation are separate concerns.

Remember: 
    Parenthesizing macro parameters prevents precedence problems, but it does not prevent repeated evaluation or side effects.
