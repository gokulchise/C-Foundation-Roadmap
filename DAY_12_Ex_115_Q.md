Exercise 115: Safe Buffer Slicing and Cursor Management

Concepts: Buffer slicing, cursor management, boundary checking and sequential data access.

1. Objective
Write a C program to create bounded buffer slices, sequentially read bytes, advance a cursor and calculate remaining data without accessing memory outside the buffer.

2. Input
const uint8_t buffer[] = {
    10U, 20U, 30U, 40U, 50U,
    60U, 70U, 80U, 90U, 100U
};

- Define a buffer cursor structure:
typedef struct
{
    const uint8_t *data;
    size_t length;
    size_t position;

} BufferCursor_t;

- Define the status codes:
typedef enum
{
    BUFFER_SUCCESS,
    BUFFER_NULL_POINTER,
    BUFFER_OUT_OF_BOUNDS,
    BUFFER_INVALID_STATE

} BufferStatus_t;

3. Programming requirements
- Implement the following functions:
BufferStatus_t Buffer_Init(
    BufferCursor_t *cursor,
    const uint8_t *data,
    size_t length);

BufferStatus_t Buffer_Slice(
    const BufferCursor_t *source,
    size_t offset,
    size_t length,
    BufferCursor_t *slice);

BufferStatus_t Buffer_ReadByte(
    BufferCursor_t *cursor,
    uint8_t *value);

BufferStatus_t Buffer_Skip(
    BufferCursor_t *cursor,
    size_t count);

BufferStatus_t Buffer_GetRemaining(
    const BufferCursor_t *cursor,
    size_t *remaining);

BufferStatus_t Buffer_Reset(
    BufferCursor_t *cursor);

Conditions:
- Validate all pointer parameters.
- Initialize the cursor position to zero.
- Create slices without copying buffer data.
- Automatically advance the cursor after a successful read.
- Reject operations beyond buffer boundaries.
- Allow empty slices and one-past-end cursor positions.
- Reject invalid cursor states where position exceeds length.
- Preserve cursor state and outputs on failure.
- Do not use dynamic memory allocation.

4. Buffer slicing concept

    Original buffer — 10 bytes
    
    0       1       2       3       4       5       6       7       8       9   
    10      20      30      40      50      60      70      80      90      100 
                            |________________________|
                          Slice: offset = 3, length = 4 

                            40      50      60      70 
                            0       1       2       3 
                            Slice-relative indices 

    The slice references the original memory. No data is copied. 

5. Expected output
--- Safe Buffer Slicing and Cursor Management ---

Original Buffer: 10 20 30 40 50 60 70 80 90 100

--- Cursor Operations ---

Initial Position   : 0
Remaining Bytes    : 10

Read Byte          : 10
Current Position   : 1

Read Byte          : 20
Current Position   : 2

Skip 3 Bytes       : SUCCESS
Current Position   : 5

Read Byte          : 60
Current Position   : 6
Remaining Bytes    : 4

--- Buffer Slicing ---

Slice Offset       : 3
Slice Length       : 4
Slice Data         : 40 50 60 70

Slice Position     : 0
Slice Read Byte    : 40
Slice Position     : 1
Original Position  : 6

--- Boundary Tests ---

NULL Pointer Test        : PASSED
Invalid Slice Test       : PASSED
End of Buffer Test       : PASSED
Empty Slice Test         : PASSED
Extreme Size Test        : PASSED
Invalid Cursor Test      : PASSED
State Preservation Test  : PASSED
Cursor Reset Test        : PASSED

Buffer Management Status: COMPLETED

6. Test cases
Operation	                        Expected result
Slice offset 3, length 4	        40 50 60 70
Slice offset 8, length 3	        OUT_OF_BOUNDS
Slice offset 10, length 0	        SUCCESS
Read at position 10	                OUT_OF_BOUNDS
Skip beyond remaining bytes	        OUT_OF_BOUNDS
Skip SIZE_MAX bytes	                OUT_OF_BOUNDS
Position greater than length	    INVALID_STATE
Reset cursor	                    Position = 0
NULL pointer	                    NULL_POINTER

7. Hints
- Safe slice validation:
if (offset > source->length ||
    length > source->length - offset)
{
    return BUFFER_OUT_OF_BOUNDS;
}

- Create a zero-copy slice:
slice->data = source->data + offset;
slice->length = length;
slice->position = 0U;

- Sequential byte reading after validation:
*value = cursor->data[cursor->position];

cursor->position++;

- Safe cursor movement after validating the cursor state:
if (count > cursor->length - cursor->position)
{
    return BUFFER_OUT_OF_BOUNDS;
}

cursor->position += count;

8. Practical embedded applications
Application	                Purpose
UART packet parsing	        Sequential byte extraction
SPI communication	        Decode received data frames
CAN communication	        Extract payload fields
DMA buffers	                Zero-copy buffer processing
Protocol middleware	        Header and payload slicing
EEPROM	                    Sequential configuration reading

Time complexity: O(1) per buffer operation.
Auxiliary space: O(1).

Implementation assumptions: 
    Slice offsets are relative to the source buffer's beginning, not its current cursor position. Each slice maintains an independent cursor. The original memory must remain valid throughout the slice's lifetime, and initialization requires a non-NULL data pointer even for empty buffers.

Remember: 
    Validate cursor → Check remaining capacity → Perform operation → Update cursor.
