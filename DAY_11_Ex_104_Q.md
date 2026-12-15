Exercise 104: Safe Signed Division and Remainder

Concepts: Signed division, remainder, division-by-zero protection and arithmetic overflow.

1. Objective
Write a C program to safely calculate the quotient and remainder of two int32_t values without causing undefined behaviour.

2. Input
int32_t dividend = -17;
int32_t divisor = 5;

int32_t quotient = 0;
int32_t remainder = 0;

3. Programming requirements
- Define the following status codes:
typedef enum
{
    ARITH_SUCCESS,
    ARITH_DIVIDE_BY_ZERO,
    ARITH_OVERFLOW,
    ARITH_NULL_POINTER,
    ARITH_INVALID_PARAMETER

} ArithmeticStatus_t;

- Implement the following functions:
ArithmeticStatus_t Safe_Divide(int32_t a,
                               int32_t b,
                               int32_t *result);

ArithmeticStatus_t Safe_Remainder(int32_t a,
                                  int32_t b,
                                  int32_t *result);

ArithmeticStatus_t Safe_DivMod(int32_t a,
                               int32_t b,
                               int32_t *quotient,
                               int32_t *remainder);

Conditions:
- Validate all output pointers.
- Detect division by zero.
- Detect the "INT32_MIN / -1" overflow condition.
- Reject "INT32_MIN % -1" as well.
- Support positive and negative operands.
- Preserve output values when an operation fails.
- Reject identical quotient and remainder pointers in "Safe_DivMod()"".
- Do not use "int64_t" intermediate calculations.

4. Test cases
    Dividend	Divisor	    Quotient	    Remainder
    17	        5	        3	            2
    −17	        5	        −3	            −2
    17	        −5	        −3	            2
    −17	        −5	        3	            −2
    0	        5	        0	            0
    100	        0	        ERROR	        ERROR
    INT32_MIN	−1	        OVERFLOW	    OVERFLOW
    INT32_MIN	1	        −2147483648	    0

5. Expected output
--- Safe Signed Division and Remainder ---

17 / 5    : Quotient = 3, Remainder = 2
-17 / 5   : Quotient = -3, Remainder = -2
17 / -5   : Quotient = -3, Remainder = 2
-17 / -5  : Quotient = 3, Remainder = -2
0 / 5     : Quotient = 0, Remainder = 0

100 / 0        : DIVIDE_BY_ZERO
INT32_MIN / -1 : OVERFLOW
INT32_MIN / 1  : Quotient = -2147483648, Remainder = 0

NULL Pointer Test        : PASSED
Result Preservation Test : PASSED
Identical Pointer Test   : PASSED

Safe Division Status: COMPLETED

6. Hints
- Division-by-zero validation:
if (b == 0)
{
    return ARITH_DIVIDE_BY_ZERO;
}

- Signed overflow validation:
if ((a == INT32_MIN) && (b == -1))
{
    return ARITH_OVERFLOW;
}

- Perform arithmetic after validation:
*quotient = a / b;
*remainder = a % b;

In C11, integer division truncates towards zero, and a nonzero remainder has the same sign as the dividend.

7. Practical embedded applications
Application	                    Purpose
Motor speed calculation	        Prevent division errors
ADC scaling	                    Safe integer calculations
Sensor calibration	            Handle signed measurements
Encoder processing	            Calculate position and direction
Fixed-point arithmetic	        Prevent arithmetic overflow

Time complexity: O(1).
Auxiliary space: O(1).

Implementation rule: 
    Reject invalid arithmetic operations instead of returning saturated results.

Remember: 
    Checking for a zero divisor alone is insufficient. Signed division and remainder also require protection against the minimum-value divided by −1 case.
