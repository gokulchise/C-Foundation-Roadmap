
Exercise 102: Checked Signed Addition and Subtraction

Concepts: Signed integer overflow, underflow, boundary validation and safe arithmetic.

1. Objective
Write a C program to perform safe addition and subtraction of two int32_t values without causing signed integer overflow.

2. Input
int32_t a = 1000;
int32_t b = 2000;

int32_t maximum = INT32_MAX;
int32_t minimum = INT32_MIN;

- Valid signed 32-bit integer range:

        INT32_MIN-------------------|-------------------INT32_MAX 
        -2147483648                 0                   2147483647
                            Valid result range 
    Results outside this range must be rejected before performing arithmetic.

3. Programming requirements
- Define the following status codes:
typedef enum
{
    ARITH_SUCCESS,
    ARITH_OVERFLOW,
    ARITH_UNDERFLOW,
    ARITH_NULL_POINTER

} ArithmeticStatus_t;

- Implement the following functions:
ArithmeticStatus_t Safe_Add(int32_t a,
                            int32_t b,
                            int32_t *result);

ArithmeticStatus_t Safe_Subtract(int32_t a,
                                 int32_t b,
                                 int32_t *result);

Conditions:
- Validate the result pointer.
- Check for overflow and underflow before performing arithmetic.
- Use "INT32_MAX" and "INT32_MIN".
- Do not use "int64_t" for intermediate calculations.
- Preserve the previous result if an operation fails.
- Handle all possible "int32_t" input values.
- Avoid undefined behaviour.

4. Expected output
--- Checked Signed Addition ---

1000 + 2000         : SUCCESS, Result = 3000
-1000 + 500         : SUCCESS, Result = -500
INT32_MAX + 1       : OVERFLOW
INT32_MIN + (-1)    : UNDERFLOW

--- Checked Signed Subtraction ---

2000 - 1000         : SUCCESS, Result = 1000
1000 - 2000         : SUCCESS, Result = -1000
INT32_MAX - (-1)    : OVERFLOW
INT32_MIN - 1       : UNDERFLOW

NULL Pointer Test        : PASSED
Result Preservation Test : PASSED

Checked Arithmetic Status: COMPLETED

5. Boundary test cases
    Operation	                Expected result
    INT32_MAX + 0	            SUCCESS
    INT32_MAX + 1	            OVERFLOW
    INT32_MIN + (-1)	        UNDERFLOW
    INT32_MIN + INT32_MAX	    −1
    INT32_MIN - 1	            UNDERFLOW
    INT32_MAX - (-1)	        OVERFLOW
    INT32_MIN - INT32_MIN	    0
    0 - INT32_MIN	            OVERFLOW
    0 + 0	                    0
    NULL result pointer	        NULL_POINTER

6. Hints
- Addition overflow check:
if ((b > 0) && (a > INT32_MAX - b))

- Addition underflow check:
if ((b < 0) && (a < INT32_MIN - b))

- Subtraction overflow check:
if ((b < 0) && (a > INT32_MAX + b))

- Subtraction underflow check:
if ((b > 0) && (a < INT32_MIN + b))

Avoid implementing subtraction as "a + (-b)"" because negating "INT32_MIN" is not representable in "int32_t".

7. Practical embedded applications
Application	                                Purpose
Motor position calculation	                Prevent position overflow
Encoder accumulation	                    Protect signed counters
PID controller	                            Protect arithmetic calculations
Sensor offset compensation	                Prevent out-of-range results
Fixed-point arithmetic	                    Maintain numerical reliability

Time complexity: O(1).
Auxiliary space: O(1).

Implementation rule: 
    Reject invalid results rather than saturating them. Here, UNDERFLOW means an integer result below INT32_MIN.

Remember: 
    Unlike unsigned wraparound, overflowing signed arithmetic causes undefined behaviour in C. Always validate before calculating.
