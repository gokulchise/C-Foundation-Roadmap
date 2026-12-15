Exercise 108: Pointer Arithmetic and Boundary Checking

Concepts: Pointer arithmetic, array traversal, bounds checking and safe memory access.

1. Objective
Write a C program to safely read and modify array elements using pointer arithmetic while preventing out-of-bounds memory access.

2. Input
int32_t samples[] = {100, 200, 300, 400, 500};

size_t length = sizeof(samples) / sizeof(samples[0]);

int32_t output = 0;

3. Programming requirements
- Define the following status codes:
typedef enum
{
    PTR_SUCCESS,
    PTR_NULL_POINTER,
    PTR_OUT_OF_BOUNDS

} PointerStatus_t;

- Implement the following functions:
PointerStatus_t Array_Read(
    const int32_t *array,
    size_t length,
    int32_t index,
    int32_t *output);

PointerStatus_t Array_Write(
    int32_t *array,
    size_t length,
    int32_t index,
    int32_t value);

Conditions:
- Validate all pointer parameters.
- Reject negative indices.
- Reject indices greater than or equal to the array length.
- Use pointer arithmetic instead of array indexing.
- Validate the index before performing pointer arithmetic.
- Preserve output values and array contents on failure.
- Handle zero-length arrays safely.

4. Pointer arithmetic concept

    Index 0     Index 1     Index 2     Index 3     Index 4 
    100         200         300         400         500 
    +0 bytes    +4 bytes    +8 bytes    +12 bytes   +16 bytes 
       |                       |
    array                   array + 2 => *(array + 2) = 300 

   Assuming 8-bit bytes, each int32_t element occupies 4 bytes. Pointer arithmetic automatically accounts for element size.

 5. Expected output
 --- Safe Pointer Arithmetic ---

Original Array: 100 200 300 400 500

Read Index 2  : SUCCESS, Value = 300
Read Index 4  : SUCCESS, Value = 500
Read Index 5  : OUT_OF_BOUNDS
Read Index -1 : OUT_OF_BOUNDS

Write Index 2 : SUCCESS, Value = 999
Write Index 5 : OUT_OF_BOUNDS

Updated Array: 100 200 999 400 500

--- Boundary Tests ---

NULL Pointer Test        : PASSED
Zero Length Test         : PASSED
Output Preservation Test : PASSED
Array Preservation Test  : PASSED

Safe Pointer Arithmetic Status: COMPLETED

6. Test cases
Operation	                Index	Expected result
Read	                    0	    100
Read	                    4	    500
Read	                    5	    OUT_OF_BOUNDS
Read	                    −1	    OUT_OF_BOUNDS
Write 999	                2	    SUCCESS
Write 999	                5	    OUT_OF_BOUNDS
Read with zero length	    0	    OUT_OF_BOUNDS
Read with NULL array	    0	    NULL_POINTER
Read with NULL output	    0	    NULL_POINTER

7. Hints
- Boundary validation:
if ((index < 0) ||
    ((uintmax_t)index >= (uintmax_t)length))
{
    return PTR_OUT_OF_BOUNDS;
}

- Read using pointer arithmetic:
*output = *(array + index);

- Write using pointer arithmetic:
*(array + index) = value;

Time complexity: O(1) per operation.
Auxiliary space: O(1).

Practical embedded applications: 
    ADC sample buffers, UART receive buffers, sensor data arrays, lookup tables and DMA buffer processing.

Implementation limitation: 
    The caller must supply a valid array pointer and its actual length. Bounds checking cannot protect against an incorrectly supplied array length.

Remember: 
    Validate the pointer → Validate the index → Perform pointer arithmetic → Dereference.