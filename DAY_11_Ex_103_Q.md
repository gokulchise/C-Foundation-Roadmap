Exercise 103: Checked Unsigned Multiplication

Concepts: Unsigned multiplication, arithmetic overflow detection, range validation and defensive programming.

1. Objective
Write a C program to safely multiply two uint32_t values by detecting overflow before performing multiplication.

2. Input
uint32_t a = 50000U;
uint32_t b = 50000U;

uint32_t maximum = UINT32_MAX;

- Valid result range: 0 to 4294967295.

3. Programming requirements
- Define the following status codes:
typedef enum
{
    ARITH_SUCCESS,
    ARITH_OVERFLOW,
    ARITH_NULL_POINTER

} ArithmeticStatus_t;

- Implement the following function:
ArithmeticStatus_t Safe_Multiply(uint32_t a,
                                 uint32_t b,
                                 uint32_t *result);

Conditions:
- Validate the result pointer.
- Detect overflow before multiplication.
- Handle multiplication by zero safely.
- Use UINT32_MAX for range validation.
- Do not use uint64_t for intermediate calculations.
- Preserve the previous result if multiplication fails.
- Avoid division by zero during overflow checking.

4. Overflow concept

        Unchecked multiplication                    Checked multiplication 
            65535 * 65536                               65536 * 65536 
            4294967296                                  4294967296 
                |                                           |
        Unsigned 32-bit wraparound                  Range validation [Checked] 
                0                                       Overflow detected 
                |                                           |
        Incorrect mathematical result               Previous result preserved 

5. Expected output
--- Checked Unsigned Multiplication ---

100 * 200           : SUCCESS, Result = 20000
50000 * 50000       : SUCCESS, Result = 2500000000
65535 * 65535       : SUCCESS, Result = 4294836225
65536 * 65536       : OVERFLOW
UINT32_MAX * 1      : SUCCESS, Result = 4294967295
UINT32_MAX * 2      : OVERFLOW
UINT32_MAX * 0      : SUCCESS, Result = 0
0 * UINT32_MAX      : SUCCESS, Result = 0

NULL Pointer Test        : PASSED
Result Preservation Test : PASSED

Checked Multiplication Status: COMPLETED

6. Boundary test cases
    Operand A	    Operand B	            Expected result
    0	            0	                    0
    1	            1	                    1
    65535	        65535	                4294836225
    65536	        65536	                OVERFLOW
    UINT32_MAX	    1	                    UINT32_MAX
    UINT32_MAX	    2	                    OVERFLOW
    0	            UINT32_MAX	            0
    Any value	    NULL result pointer	    NULL_POINTER

7. Hints
- Overflow detection:
if ((b != 0U) && (a > UINT32_MAX / b))
{
    return ARITH_OVERFLOW;
}

- Safe multiplication after validation:
*result = a * b;
return ARITH_SUCCESS;

The short-circuit evaluation of "&&"" prevents division by zero.

8. Practical embedded applications
Application	                    Purpose
ADC scaling	                    Prevent calculation overflow
Memory allocation	            Validate total allocation size
Timer configuration	            Calculate clock cycles safely
Energy monitoring	            Protect accumulated calculations
Communication	                Validate packet and buffer sizes

Time complexity: O(1).
Auxiliary space: O(1).

Implementation rule: 
    Reject overflowing results rather than allowing wraparound or saturation.

Remember: 
    Check using division before performing multiplication.