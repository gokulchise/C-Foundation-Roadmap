#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <assert.h>

/* Pointer operation status codes */
typedef enum
{
    PTR_SUCCESS,
    PTR_NULL_POINTER,
    PTR_OUT_OF_BOUNDS

} PointerStatus_t;

/* Calculate distance between two pointers */
PointerStatus_t Buffer_GetDistance(
    const uint8_t *first,
    const uint8_t *second,
    ptrdiff_t *distance)
{
    if (first == NULL || second == NULL || distance == NULL)
        return PTR_NULL_POINTER;

    *distance = second - first;

    return PTR_SUCCESS;
}

/* Calculate remaining buffer elements */
PointerStatus_t Buffer_GetRemaining(
    const uint8_t *current,
    const uint8_t *end,
    size_t *remaining)
{
    if (current == NULL || end == NULL || remaining == NULL)
        return PTR_NULL_POINTER;

    if (current > end)
        return PTR_OUT_OF_BOUNDS;

    *remaining = (size_t)(end - current);

    return PTR_SUCCESS;
}

/* Safely move a pointer within the buffer */
PointerStatus_t Buffer_Move(
    const uint8_t *buffer,
    size_t length,
    const uint8_t *current,
    ptrdiff_t offset,
    const uint8_t **result)
{
    /* Validate pointers */
    if (buffer == NULL || current == NULL || result == NULL)
        return PTR_NULL_POINTER;

    /* Validate representable buffer length */
    if ((uintmax_t)length > (uintmax_t)PTRDIFF_MAX)
        return PTR_OUT_OF_BOUNDS;

    const uint8_t *end = buffer + length;

    /* Validate current position */
    if (current < buffer || current > end)
        return PTR_OUT_OF_BOUNDS;

    ptrdiff_t position = current - buffer;
    ptrdiff_t total = (ptrdiff_t)length;

    /* Validate movement before pointer arithmetic */
    if (offset < -position || offset > total - position)
        return PTR_OUT_OF_BOUNDS;

    *result = current + offset;

    return PTR_SUCCESS;
}

/* Main function */
int main(void)
{
    const uint8_t buffer[] = {
        10U, 20U, 30U, 40U,
        50U, 60U, 70U, 80U
    };

    size_t length = sizeof(buffer) / sizeof(buffer[0]);

    const uint8_t *start = buffer;
    const uint8_t *current = buffer + 3;
    const uint8_t *end = buffer + length;
    const uint8_t *result = start;

    ptrdiff_t distance = 0;
    ptrdiff_t reverse = 0;
    size_t remaining = 0U;

    puts("--- Pointer Difference and Buffer Navigation ---\n");

    /* 1. Display buffer contents */
    printf("Buffer:");

    for (const uint8_t *p = start; p != end; ++p)
    {
        printf(" %u", (unsigned int)*p);
    }

    puts("\n");

    /* 2. Calculate pointer differences */
    assert(Buffer_GetDistance(start, current, &distance)
           == PTR_SUCCESS);

    assert(Buffer_GetDistance(current, start, &reverse)
           == PTR_SUCCESS);

    assert(Buffer_GetRemaining(current, end, &remaining)
           == PTR_SUCCESS);

    assert(distance == 3 && reverse == -3 && remaining == 5U);

    printf("Current Value      : %u\n", (unsigned int)*current);
    printf("Current Position   : %td\n", current - start);
    printf("Pointer Distance   : %td\n", distance);
    printf("Reverse Distance   : %td\n", reverse);
    printf("Remaining Elements : %zu\n", remaining);

    /* 3. Buffer movement tests */
    puts("\n--- Buffer Movement ---\n");

    const ptrdiff_t offsets[] = {2, -2, 5, 6, -4};
    const ptrdiff_t positions[] = {5, 1, 8};

    for (size_t i = 0;
         i < sizeof(offsets) / sizeof(offsets[0]);
         ++i)
    {
        result = start;

        PointerStatus_t status =
            Buffer_Move(buffer, length, current,
                        offsets[i], &result);

        printf("Move %+td : ", offsets[i]);

        if (i < 3U)
        {
            assert(status == PTR_SUCCESS);
            assert(result - start == positions[i]);

            printf("SUCCESS, Position = %td",
                   result - start);

            /* Never dereference the end pointer */
            if (result == end)
                puts(" (END)");
            else
                printf(", Value = %u\n",
                       (unsigned int)*result);
        }
        else
        {
            assert(status == PTR_OUT_OF_BOUNDS);
            assert(result == start);

            puts("OUT_OF_BOUNDS");
        }
    }

    /* 4. Boundary tests */
    puts("\n--- Boundary Tests ---\n");

    /* NULL pointer validation */
    assert(Buffer_GetDistance(NULL, current, &distance)
           == PTR_NULL_POINTER);

    assert(Buffer_GetDistance(start, current, NULL)
           == PTR_NULL_POINTER);

    assert(Buffer_GetRemaining(current, NULL, &remaining)
           == PTR_NULL_POINTER);

    assert(Buffer_GetRemaining(current, end, NULL)
           == PTR_NULL_POINTER);

    assert(Buffer_Move(NULL, length, current, 0, &result)
           == PTR_NULL_POINTER);

    assert(Buffer_Move(buffer, length, NULL, 0, &result)
           == PTR_NULL_POINTER);

    assert(Buffer_Move(buffer, length, current, 0, NULL)
           == PTR_NULL_POINTER);

    puts("NULL Pointer Test        : PASSED");

    /* End pointer and boundary navigation */
    assert(Buffer_GetRemaining(end, end, &remaining)
           == PTR_SUCCESS);

    assert(remaining == 0U);

    assert(Buffer_Move(buffer, length, end, -1, &result)
           == PTR_SUCCESS);

    assert(result == end - 1);

    assert(Buffer_Move(buffer, length, current, 0, &result)
           == PTR_SUCCESS);

    assert(result == current);

    assert(Buffer_Move(buffer, length, current, -3, &result)
           == PTR_SUCCESS);

    assert(result == start);

    assert(Buffer_Move(buffer, length, end, 1, &result)
           == PTR_OUT_OF_BOUNDS);

    puts("End Pointer Test         : PASSED");

    /* Extreme offset tests */
    assert(Buffer_Move(buffer, length, current,
                       PTRDIFF_MAX, &result)
           == PTR_OUT_OF_BOUNDS);

    assert(Buffer_Move(buffer, length, current,
                       PTRDIFF_MIN, &result)
           == PTR_OUT_OF_BOUNDS);

    puts("Extreme Offset Test      : PASSED");

    /* Output preservation test */
    assert(Buffer_GetRemaining(end, start, &remaining)
           == PTR_OUT_OF_BOUNDS);

    assert(result == start &&
           distance == 3 &&
           remaining == 0U);

    puts("Output Preservation Test : PASSED");

    puts("\nBuffer Navigation Status: COMPLETED");

    return 0;
}