Exercise 113: Memory Alignment and Unaligned Access

Concepts: Memory alignment, _Alignof, unaligned memory access, byte ordering and safe binary decoding.

1. Objective
Write a C program to check memory address alignment and safely read 16-bit and 32-bit unsigned integers from potentially unaligned byte-buffer locations.

2. Input
_Alignas(uint32_t) uint8_t buffer[] = {
    0xAA, 0x34, 0x12, 0x78,
    0x56, 0x34, 0x12, 0x55
};

uint16_t value16 = 0U;
uint32_t value32 = 0U;

size_t length = sizeof(buffer);

3. Programming requirements
- Define the following status codes:
typedef enum
{
    MEM_SUCCESS,
    MEM_NULL_POINTER,
    MEM_INVALID_ALIGNMENT,
    MEM_OUT_OF_BOUNDS

} MemoryStatus_t;

- Implement the following functions:
MemoryStatus_t Memory_IsAligned(
    const void *address,
    size_t alignment,
    bool *result);

MemoryStatus_t Memory_ReadU16LE(
    const uint8_t *buffer,
    size_t length,
    size_t offset,
    uint16_t *result);

MemoryStatus_t Memory_ReadU32LE(
    const uint8_t *buffer,
    size_t length,
    size_t offset,
    uint32_t *result);

Conditions:
- Validate all pointer parameters.
- Reject zero and non-power-of-two alignment requirements.
- Use uintptr_t for address alignment checking.
- Use _Alignof() to determine natural type alignment.
- Decode integers using little-endian byte ordering.
- Prevent out-of-bounds access and offset arithmetic overflow.
- Do not dereference potentially unaligned typed pointers.
- Preserve output values on failure.

4. Memory alignment concept

    Example: 4-byte alignment on STM32F407

        +0      +1      +2      +3      +4      +5      +6      +7
        AA      34      12      78      56      34      12      55
        |                               |
        Aligned                         Aligned 
                |_______|       |_______________________|
               16-bit read            32-bit read 
                 0x1234                0x12345678 

        Byte-wise decoding allows safe reads starting at unaligned offsets such as 1 and 3.

5. Expected output

--- Memory Alignment and Unaligned Access ---

Alignment Check (4-byte alignment):

Offset 0 : ALIGNED
Offset 1 : UNALIGNED
Offset 2 : UNALIGNED
Offset 3 : UNALIGNED
Offset 4 : ALIGNED

--- Safe Memory Reading ---

16-bit Read at Offset 1:
Value = 0x1234 (4660)

32-bit Read at Offset 3:
Value = 0x12345678 (305419896)

16-bit Read at Offset 7 : OUT_OF_BOUNDS
32-bit Read at Offset 5 : OUT_OF_BOUNDS

--- Boundary Tests ---

NULL Pointer Test        : PASSED
Invalid Alignment Test   : PASSED
Zero Length Test         : PASSED
Extreme Offset Test      : PASSED
Output Preservation Test : PASSED

Safe Memory Access Status: COMPLETED

6. Test cases
Operation	                        Expected result
4-byte alignment at offset 0	    ALIGNED
4-byte alignment at offset 1	    UNALIGNED
4-byte alignment at offset 4	    ALIGNED
Alignment requirement 0 or 3	    INVALID_ALIGNMENT
16-bit read at offset 1	            0x1234
32-bit read at offset 3	            0x12345678
16-bit read at offset 7	            OUT_OF_BOUNDS
32-bit read at offset 5	            OUT_OF_BOUNDS
Read at SIZE_MAX	                OUT_OF_BOUNDS
NULL pointer	                    NULL_POINTER

7. Hints
- Check address alignment:
*result = ((uintptr_t)address % alignment) == 0U;

- Safe boundary validation:
if (offset > length || length - offset < 4U)
{
    return MEM_OUT_OF_BOUNDS;
}

- Decode a 16-bit little-endian value:
*result = (uint16_t)(
    (uint32_t)buffer[offset] |
    ((uint32_t)buffer[offset + 1U] << 8)
);

- Avoid unsafe access:
// Do not use this approach 
uint32_t value = *(const uint32_t *)(buffer + 3);

8. Practical embedded applications
Application	                    Purpose
UART packet parsing	            Decode multi-byte fields
CAN communication	            Extract binary signal values
EEPROM data processing	        Decode stored configuration
DMA buffers     	            Handle data alignment
ARM Cortex-M firmware	        Avoid unsafe memory accesses

Time complexity: O(1).
Auxiliary space: O(1).

Implementation assumption: 
    Use 8-bit bytes and a conventional byte-addressed platform supporting "uintptr_t", such as STM32F407. 
    The caller must provide valid memory and accurate buffer lengths.

Remember: 
    An address can be inside a valid buffer and still be incorrectly aligned for a particular data type. Byte-wise decoding avoids unaligned typed-pointer dereferencing.
