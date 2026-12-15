Exercise 99: Mixed Signed and Unsigned Comparisons

Concepts: Signed and unsigned integers, usual arithmetic conversions, implicit conversion and safe comparisons.

1. Objective
Write a C program to demonstrate unexpected results when comparing signed and unsigned integers and implement a safe comparison function.

2. Input
int32_t a = -10;
uint32_t b = 20U;

int32_t c = 100;
uint32_t d = 200U;

int32_t e = -1;
uint32_t f = UINT32_MAX;

3. Comparison concept
- Consider the following expression on a typical STM32F407 platform:
int32_t a = -10;
uint32_t b = 20U;
if (a < b)

            int32_t a = -10;            uint32_t b = 20;
                                |
            Implicit conversion of signed operand to "unsigned"
                                |
    converted a = 4294967286;           Unchanged b = 20;
            0xFFFFFFF6                  0x00000014
                                |
                        4294967286 < 20 
                    FALSE - Unexpected result 

4. Programming requirements
- Implement the following functions:
void DemonstrateUnsafeComparison(void);
int8_t SafeCompare(int32_t signed_value,
                   uint32_t unsigned_value);
void DemonstrateSafeComparison(void);

Return values of "SafeCompare()"":
- Return value	    Meaning
    −1	            Signed value is smaller
    0	            Both values are equal
    1	            Signed value is greater

Conditions:
- Demonstrate direct signed and unsigned comparisons.
- Display the converted unsigned value.
- Check whether the signed operand is negative before casting.
- Perform unsigned comparison only when the signed operand is nonnegative.
- Handle all possible int32_t and uint32_t values.
- Use portable format specifiers.

5. Expected output
--- Unsafe Comparison ---

-10 < 20          : FALSE
Converted -10     : 4294967286

100 < 200         : TRUE

-1 == UINT32_MAX  : TRUE

--- Safe Comparison ---

Compare(-10, 20)         : -1
Compare(100, 200)        : -1
Compare(-1, UINT32_MAX)  : -1
Compare(200, 100)        : 1
Compare(100, 100)        : 0

Safe Comparison Status: COMPLETED

6. Test cases
    Signed value	Unsigned value	Expected return
    −10	            20	            −1
    100	            200	            −1
    200	            100	            1
    100	            100	            0
    −1	            4294967295	    −1
    0	            0	            0
    INT32_MIN	    0	            −1
    INT32_MAX	    UINT32_MAX	    −1

7. Hints
- Check negative values first:
if (signed_value < 0)
{
    return -1;
}

- Convert only after validation:
uint32_t converted = (uint32_t)signed_value;

Practical embedded applications: 
    Array index validation, buffer length checking, sensor threshold comparison, ADC calculations and communication packet validation.

Implementation note: 
    The direct comparison demonstration assumes 32-bit int and typical STM32 integer conversion rules. It may intentionally generate -Wsign-compare compiler warnings. The safe comparison function should be warning-free.

Remember: 
    Never directly compare signed and unsigned integers without understanding their conversion rules.
