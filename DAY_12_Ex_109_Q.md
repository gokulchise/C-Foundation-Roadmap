Exercise 109: Pointer Difference and Buffer Navigation

Concepts: Pointer subtraction, ptrdiff_t, buffer traversal and boundary validation.

1. Objective
Write a C program to calculate the distance between two pointers, navigate through a buffer and determine the remaining number of elements without accessing memory outside the buffer.

2. Input
uint8_t buffer[] = {
    10U, 20U, 30U, 40U,
    50U, 60U, 70U, 80U
};

size_t length = sizeof(buffer) / sizeof(buffer[0]);

const uint8_t *start = buffer;
const uint8_t *current = buffer + 3;
const uint8_t *end = buffer + length;

3. Programming requirements
- Define the following status codes:
typedef enum
{
    PTR_SUCCESS,
    PTR_NULL_POINTER,
    PTR_OUT_OF_BOUNDS

} PointerStatus_t;

- Implement the following functions:
PointerStatus_t Buffer_GetDistance(
    const uint8_t *first,
    const uint8_t *second,
    ptrdiff_t *distance);

PointerStatus_t Buffer_GetRemaining(
    const uint8_t *current,
    const uint8_t *end,
    size_t *remaining);

PointerStatus_t Buffer_Move(
    const uint8_t *buffer,
    size_t length,
    const uint8_t *current,
    ptrdiff_t offset,
    const uint8_t **result);

Conditions:
- Validate all pointer parameters.
- Use ptrdiff_t for pointer subtraction.
- Support forward and backward navigation.
- Reject movements outside the buffer.
- Allow a pointer to reach the one-past-end position, but never dereference it.
- Validate movement before performing pointer arithmetic.
- Preserve output values on failure.
- Avoid signed overflow when validating large offsets.

4. Buffer navigation concept

    0       1       2       3       4       5       6       7       8 
    10      20      30      40      50      60      70      80      - 
    |                       |                                       |
    Start                   Current                                 End 
    |______Distance = 3_____|____________Remaining = 5 _____________|
                        
                    Buffer length = 8 elements

The end pointer represents the one-past-end position, not an accessible array element.

5. Expected output

--- Pointer Difference and Buffer Navigation ---

Buffer: 10 20 30 40 50 60 70 80

Current Value       : 40
Current Position    : 3
Pointer Distance    : 3
Reverse Distance    : -3
Remaining Elements  : 5

--- Buffer Movement ---

Move +2 : SUCCESS, Position = 5, Value = 60
Move -2 : SUCCESS, Position = 1, Value = 20
Move +5 : SUCCESS, Position = 8 (END)
Move +6 : OUT_OF_BOUNDS
Move -4 : OUT_OF_BOUNDS

--- Boundary Tests ---

NULL Pointer Test        : PASSED
End Pointer Test         : PASSED
Extreme Offset Test      : PASSED
Output Preservation Test : PASSED

Buffer Navigation Status: COMPLETED


6. Test cases
Each movement starts independently from index 3.

Offset	        Expected result
0	            Position 3
+2	            Position 5
−2	            Position 1
−3	            Position 0
+5	            Position 8 (END)
+6	            OUT_OF_BOUNDS
−4	            OUT_OF_BOUNDS
PTRDIFF_MAX	    OUT_OF_BOUNDS
PTRDIFF_MIN	    OUT_OF_BOUNDS

7. Hints
- Calculate pointer distance:
ptrdiff_t distance = second - first;

- Calculate remaining elements:
size_t remaining = (size_t)(end - current);

- Validate movement before adding the offset:
if ((offset < -position) ||
    (offset > total_length - position))
{
    return PTR_OUT_OF_BOUNDS;
}

Use validated ptrdiff_t values for position and total_length.

- Portable printing:
printf("Distance: %td\n", distance);
printf("Remaining: %zu\n", remaining);

Time complexity: O(1) per operation.
Auxiliary space: O(1).

Practical embedded applications: 
    UART packet parsing, ADC buffer traversal, DMA buffer processing and binary protocol decoding.

Implementation limitation: 
    Pointer subtraction is valid only for pointers within the same array, including its one-past-end position, when the difference is representable in ptrdiff_t. The caller must guarantee this relationship and provide the actual buffer length.

Remember: 
    Pointer subtraction returns the distance in elements, not necessarily bytes.
