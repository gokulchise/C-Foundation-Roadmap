#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <assert.h>

/* Buffer cursor structure */
typedef struct
{
    const uint8_t *data;
    size_t length;
    size_t position;

} BufferCursor_t;

/* Buffer operation status codes */
typedef enum
{
    BUFFER_SUCCESS,
    BUFFER_NULL_POINTER,
    BUFFER_OUT_OF_BOUNDS,
    BUFFER_INVALID_STATE

} BufferStatus_t;

/* Validate buffer cursor */
static BufferStatus_t Buffer_Validate(
    const BufferCursor_t *cursor)
{
    if (cursor == NULL || cursor->data == NULL)
        return BUFFER_NULL_POINTER;

    if (cursor->position > cursor->length)
        return BUFFER_INVALID_STATE;

    return BUFFER_SUCCESS;
}

/* Initialize buffer cursor */
BufferStatus_t Buffer_Init(BufferCursor_t *cursor,
                           const uint8_t *data,
                           size_t length)
{
    if (cursor == NULL || data == NULL)
        return BUFFER_NULL_POINTER;

    *cursor = (BufferCursor_t){data, length, 0U};

    return BUFFER_SUCCESS;
}

/* Create a zero-copy buffer slice */
BufferStatus_t Buffer_Slice(const BufferCursor_t *source,
                            size_t offset,
                            size_t length,
                            BufferCursor_t *slice)
{
    if (slice == NULL)
        return BUFFER_NULL_POINTER;

    BufferStatus_t status = Buffer_Validate(source);

    if (status != BUFFER_SUCCESS)
        return status;

    /* Validate slice boundaries */
    if (offset > source->length ||
        length > source->length - offset)
    {
        return BUFFER_OUT_OF_BOUNDS;
    }

    return Buffer_Init(slice,
                       source->data + offset,
                       length);
}

/* Read one byte and advance cursor */
BufferStatus_t Buffer_ReadByte(BufferCursor_t *cursor,
                               uint8_t *value)
{
    if (value == NULL)
        return BUFFER_NULL_POINTER;

    BufferStatus_t status = Buffer_Validate(cursor);

    if (status != BUFFER_SUCCESS)
        return status;

    if (cursor->position == cursor->length)
        return BUFFER_OUT_OF_BOUNDS;

    *value = cursor->data[cursor->position];

    ++cursor->position;

    return BUFFER_SUCCESS;
}

/* Skip a specified number of bytes */
BufferStatus_t Buffer_Skip(BufferCursor_t *cursor,
                           size_t count)
{
    BufferStatus_t status = Buffer_Validate(cursor);

    if (status != BUFFER_SUCCESS)
        return status;

    if (count > cursor->length - cursor->position)
        return BUFFER_OUT_OF_BOUNDS;

    cursor->position += count;

    return BUFFER_SUCCESS;
}

/* Calculate remaining bytes */
BufferStatus_t Buffer_GetRemaining(
    const BufferCursor_t *cursor,
    size_t *remaining)
{
    if (remaining == NULL)
        return BUFFER_NULL_POINTER;

    BufferStatus_t status = Buffer_Validate(cursor);

    if (status != BUFFER_SUCCESS)
        return status;

    *remaining = cursor->length - cursor->position;

    return BUFFER_SUCCESS;
}

/* Reset cursor position */
BufferStatus_t Buffer_Reset(BufferCursor_t *cursor)
{
    BufferStatus_t status = Buffer_Validate(cursor);

    if (status != BUFFER_SUCCESS)
        return status;

    cursor->position = 0U;

    return BUFFER_SUCCESS;
}

/* Display buffer contents */
static void PrintBuffer(const BufferCursor_t *cursor)
{
    for (size_t i = 0U; i < cursor->length; ++i)
    {
        printf(" %u", (unsigned int)cursor->data[i]);
    }

    putchar('\n');
}

/* Main function */
int main(void)
{
    const uint8_t buffer[] = {
        10U, 20U, 30U, 40U, 50U,
        60U, 70U, 80U, 90U, 100U
    };

    BufferCursor_t cursor = {0};
    BufferCursor_t slice = {0};
    BufferCursor_t empty = {0};

    uint8_t value = 0U;
    size_t remaining = 0U;

    /* 1. Initialize buffer */
    assert(Buffer_Init(&cursor, buffer, sizeof(buffer))
           == BUFFER_SUCCESS);

    puts("--- Safe Buffer Slicing and Cursor Management ---\n");

    printf("Original Buffer:");
    PrintBuffer(&cursor);

    /* 2. Cursor operations */
    puts("\n--- Cursor Operations ---\n");

    assert(Buffer_GetRemaining(&cursor, &remaining)
           == BUFFER_SUCCESS);

    assert(remaining == 10U);

    printf("Initial Position   : %zu\n", cursor.position);
    printf("Remaining Bytes    : %zu\n", remaining);

    /* Read first two bytes */
    for (size_t i = 0U; i < 2U; ++i)
    {
        assert(Buffer_ReadByte(&cursor, &value)
               == BUFFER_SUCCESS);

        assert(value == buffer[i] &&
               cursor.position == i + 1U);

        printf("\nRead Byte          : %u\n",
               (unsigned int)value);

        printf("Current Position   : %zu\n",
               cursor.position);
    }

    /* Skip three bytes */
    assert(Buffer_Skip(&cursor, 3U) == BUFFER_SUCCESS);

    assert(cursor.position == 5U);

    puts("\nSkip 3 Bytes       : SUCCESS");

    printf("Current Position   : %zu\n",
           cursor.position);

    /* Read next byte */
    assert(Buffer_ReadByte(&cursor, &value)
           == BUFFER_SUCCESS);

    assert(Buffer_GetRemaining(&cursor, &remaining)
           == BUFFER_SUCCESS);

    assert(value == 60U &&
           cursor.position == 6U &&
           remaining == 4U);

    printf("\nRead Byte          : %u\n",
           (unsigned int)value);

    printf("Current Position   : %zu\n", cursor.position);
    printf("Remaining Bytes    : %zu\n", remaining);

    /* 3. Buffer slicing */
    puts("\n--- Buffer Slicing ---\n");

    assert(Buffer_Slice(&cursor, 3U, 4U, &slice)
           == BUFFER_SUCCESS);

    assert(slice.data == buffer + 3U &&
           slice.length == 4U &&
           slice.position == 0U);

    printf("Slice Offset       : 3\n");
    printf("Slice Length       : %zu\n", slice.length);

    printf("Slice Data         :");
    PrintBuffer(&slice);

    printf("\nSlice Position     : %zu\n",
           slice.position);

    assert(Buffer_ReadByte(&slice, &value)
           == BUFFER_SUCCESS);

    assert(value == 40U &&
           slice.position == 1U &&
           cursor.position == 6U);

    printf("Slice Read Byte    : %u\n",
           (unsigned int)value);

    printf("Slice Position     : %zu\n", slice.position);
    printf("Original Position  : %zu\n", cursor.position);

    /* 4. Boundary tests */
    puts("\n--- Boundary Tests ---\n");

    /* NULL pointer validation */
    assert(Buffer_Init(NULL, buffer, sizeof(buffer))
           == BUFFER_NULL_POINTER);

    assert(Buffer_Init(&cursor, NULL, 0U)
           == BUFFER_NULL_POINTER);

    assert(Buffer_Slice(NULL, 0U, 0U, &slice)
           == BUFFER_NULL_POINTER);

    assert(Buffer_Slice(&cursor, 0U, 0U, NULL)
           == BUFFER_NULL_POINTER);

    assert(Buffer_ReadByte(NULL, &value)
           == BUFFER_NULL_POINTER);

    assert(Buffer_ReadByte(&cursor, NULL)
           == BUFFER_NULL_POINTER);

    assert(Buffer_Skip(NULL, 1U)
           == BUFFER_NULL_POINTER);

    assert(Buffer_GetRemaining(NULL, &remaining)
           == BUFFER_NULL_POINTER);

    assert(Buffer_GetRemaining(&cursor, NULL)
           == BUFFER_NULL_POINTER);

    assert(Buffer_Reset(NULL)
           == BUFFER_NULL_POINTER);

    puts("NULL Pointer Test        : PASSED");

    /* Invalid slice and skip validation */
    assert(Buffer_Slice(&cursor, 8U, 3U, &slice)
           == BUFFER_OUT_OF_BOUNDS);

    assert(Buffer_Slice(&cursor, 11U, 0U, &slice)
           == BUFFER_OUT_OF_BOUNDS);

    assert(Buffer_Skip(&cursor, 5U)
           == BUFFER_OUT_OF_BOUNDS);

    puts("Invalid Slice Test       : PASSED");

    /* End-of-buffer validation */
    assert(Buffer_Skip(&cursor, 4U)
           == BUFFER_SUCCESS);

    assert(Buffer_ReadByte(&cursor, &value)
           == BUFFER_OUT_OF_BOUNDS);

    assert(Buffer_Skip(&cursor, 1U)
           == BUFFER_OUT_OF_BOUNDS);

    assert(Buffer_Skip(&cursor, 0U)
           == BUFFER_SUCCESS);

    assert(cursor.position == cursor.length);

    puts("End of Buffer Test       : PASSED");

    /* Empty slice validation */
    assert(Buffer_Slice(&cursor, 10U, 0U, &empty)
           == BUFFER_SUCCESS);

    assert(empty.data == buffer + sizeof(buffer));

    assert(empty.length == 0U &&
           empty.position == 0U);

    assert(Buffer_ReadByte(&empty, &value)
           == BUFFER_OUT_OF_BOUNDS);

    puts("Empty Slice Test         : PASSED");

    /* Extreme size validation */
    assert(Buffer_Skip(&cursor, SIZE_MAX)
           == BUFFER_OUT_OF_BOUNDS);

    assert(Buffer_Slice(&cursor, SIZE_MAX, 1U, &slice)
           == BUFFER_OUT_OF_BOUNDS);

    assert(Buffer_Slice(&cursor, 1U, SIZE_MAX, &slice)
           == BUFFER_OUT_OF_BOUNDS);

    puts("Extreme Size Test        : PASSED");

    /* Invalid cursor validation */
    BufferCursor_t invalid = {
        buffer, sizeof(buffer), 11U
    };

    assert(Buffer_ReadByte(&invalid, &value)
           == BUFFER_INVALID_STATE);

    assert(Buffer_Skip(&invalid, 0U)
           == BUFFER_INVALID_STATE);

    assert(Buffer_GetRemaining(&invalid, &remaining)
           == BUFFER_INVALID_STATE);

    assert(Buffer_Slice(&invalid, 0U, 1U, &slice)
           == BUFFER_INVALID_STATE);

    assert(Buffer_Reset(&invalid)
           == BUFFER_INVALID_STATE);

    puts("Invalid Cursor Test      : PASSED");

    /* State preservation validation */
    assert(cursor.data == buffer &&
           cursor.length == sizeof(buffer) &&
           cursor.position == 10U);

    assert(slice.data == buffer + 3U &&
           slice.length == 4U &&
           slice.position == 1U);

    assert(value == 40U &&
           remaining == 4U &&
           invalid.position == 11U);

    puts("State Preservation Test  : PASSED");

    /* Cursor reset validation */
    assert(Buffer_Reset(&cursor) == BUFFER_SUCCESS);

    assert(cursor.position == 0U &&
           slice.position == 1U);

    puts("Cursor Reset Test        : PASSED");

    puts("\nBuffer Management Status: COMPLETED");

    return 0;
}