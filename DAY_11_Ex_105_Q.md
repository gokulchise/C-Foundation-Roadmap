Exercise 105: Portable Shifts and Bit-Width Checks

Concepts: Bitwise shifting, shift-count validation, unsigned arithmetic and overflow protection.

1. Objective
Write a C program to safely perform left shifts, right shifts and bit-mask generation on 32-bit unsigned integers without causing undefined behaviour or unintended data loss.

2. Input
uint32_t value = 0x0000000FU;
int32_t shift_count = 4;
uint32_t result = 0U;

3. Programming requirements
- Define the following status codes:
typedef enum
{
    SHIFT_SUCCESS,
    SHIFT_INVALID_COUNT,
    SHIFT_OVERFLOW,
    SHIFT_NULL_POINTER

} ShiftStatus_t;

- Implement the following functions:
ShiftStatus_t Safe_LeftShift(uint32_t value,
                             int32_t shift,
                             uint32_t *result);

ShiftStatus_t Safe_RightShift(uint32_t value,
                              int32_t shift,
                              uint32_t *result);

ShiftStatus_t Bit_CreateMask(int32_t position,
                             uint32_t *mask);

Conditions:
- Validate all output pointers.
- Accept shift counts from 0 to 31.
- Reject negative shift counts and counts greater than or equal to 32.
- Detect left-shift overflow before performing the operation.
- Use unsigned operands for bitwise operations.
- Calculate bit width using "sizeof(uint32_t) * CHAR_BIT".
- Preserve output values when an operation fails.
- Do not use 64-bit intermediate calculations.

4. Shift operation concept

    Original value = 0x0000000F 
        0       0       0       0       -       -       -       - 
                                    |
                        Left shift by 4 positions 
        -       -       -       -       0       0       0       0 
                        Result - 0x000000F0
    Only the lowest 8 bits of the 32-bit value are illustrated.


5. Expected output
--- Safe Left Shift ---

0x0000000F << 4  : SUCCESS, Result = 0x000000F0
0x00000001 << 31 : SUCCESS, Result = 0x80000000
0x80000000 << 1  : OVERFLOW
0x00000001 << 32 : INVALID_COUNT
0x00000001 << -1 : INVALID_COUNT

--- Safe Right Shift ---

0x000000F0 >> 4  : SUCCESS, Result = 0x0000000F
0x80000000 >> 31 : SUCCESS, Result = 0x00000001
0xFFFFFFFF >> 32 : INVALID_COUNT

--- Bit Mask Generation ---

Bit 0  : 0x00000001
Bit 7  : 0x00000080
Bit 15 : 0x00008000
Bit 31 : 0x80000000
Bit 32 : INVALID_COUNT

NULL Pointer Test        : PASSED
Result Preservation Test : PASSED

Safe Shift Status: COMPLETED

6. Boundary test cases
Operation	                    Expected result
1 << 0	                        0x00000001
1 << 31	                        0x80000000
1 << 32	                        INVALID_COUNT
1 << -1	                        INVALID_COUNT
UINT32_MAX << 1	                OVERFLOW
UINT32_MAX >> 31	            0x00000001
0 << 31	                        0x00000000
Bit mask at position 31	        0x80000000
NULL output pointer	            NULL_POINTER

7. Hints
- Calculate bit width:
#define BIT_WIDTH (sizeof(uint32_t) * CHAR_BIT)

- Validate shift count:
if ((shift < 0) ||
    ((uint32_t)shift >= BIT_WIDTH))
{
    return SHIFT_INVALID_COUNT;
}

- Detect left-shift overflow after validating the count:
if (value > (UINT32_MAX >> shift))
{
    return SHIFT_OVERFLOW;
}

- Generate a bit mask:
*mask = UINT32_C(1) << position;

8. Practical embedded applications
Application	                        Purpose
GPIO configuration	                Generate pin masks
RCC peripheral control	            Enable clock bits
Peripheral registers	            Configure register fields
UART communication	                Pack and unpack data
Status registers	                Extract individual flags

Time complexity: O(1).
Auxiliary space: O(1).

Implementation rule: 
    Reject left shifts that would discard significant bits. Right shifts may intentionally discard lower bits.

Remember: 
    Always validate the shift count before performing a shift. Even unsigned operands cannot prevent undefined behaviour caused by invalid shift counts.
