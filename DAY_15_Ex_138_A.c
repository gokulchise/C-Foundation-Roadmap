
/*
Exercise 138: Array Insertion and Deletion

Concepts: Array shifting, insertion, deletion, logical size, fixed capacity and boundary validation.

1. Objective
Develop a fixed-capacity ADC sample buffer that supports inserting and deleting elements at specified indices without exceeding memory boundaries.


*/

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_CAPACITY 8U
#define ADC_MAX_VALUE   4095U

/* Array operation status codes */
typedef enum
{
    ARRAY_SUCCESS,
    ARRAY_NULL_POINTER,
    ARRAY_INVALID_INDEX,
    ARRAY_INVALID_SIZE,
    ARRAY_INVALID_VALUE,
    ARRAY_FULL,
    ARRAY_EMPTY

} ArrayStatus_t;

/* Validate buffer configuration */
static ArrayStatus_t Array_Validate(const uint16_t *buffer,
                                    size_t capacity,
                                    size_t count)
{
    if (buffer == NULL)
        return ARRAY_NULL_POINTER;

    if (capacity == 0U || capacity > BUFFER_CAPACITY ||
        count > capacity)
        return ARRAY_INVALID_SIZE;

    return ARRAY_SUCCESS;
}

/* Insert an element at the specified index */
ArrayStatus_t Array_Insert(uint16_t *buffer,
                          size_t capacity,
                          size_t *count,
                          size_t index,
                          uint16_t value)
{
    if (buffer == NULL || count == NULL)
        return ARRAY_NULL_POINTER;

    ArrayStatus_t status =
        Array_Validate(buffer, capacity, *count);

    if (status != ARRAY_SUCCESS)
        return status;

    if (index > *count)
        return ARRAY_INVALID_INDEX;

    if (*count == capacity)
        return ARRAY_FULL;

    if (value > ADC_MAX_VALUE)
        return ARRAY_INVALID_VALUE;

    /* Shift elements right */
    for (size_t i = *count; i > index; --i)
        buffer[i] = buffer[i - 1U];

    /* Insert new element */
    buffer[index] = value;

    ++(*count);

    return ARRAY_SUCCESS;
}

/* Delete an element at the specified index */
ArrayStatus_t Array_Delete(uint16_t *buffer,
                          size_t capacity,
                          size_t *count,
                          size_t index,
                          uint16_t *removed)
{
    if (buffer == NULL || count == NULL || removed == NULL)
        return ARRAY_NULL_POINTER;

    ArrayStatus_t status =
        Array_Validate(buffer, capacity, *count);

    if (status != ARRAY_SUCCESS)
        return status;

    if (*count == 0U)
        return ARRAY_EMPTY;

    if (index >= *count)
        return ARRAY_INVALID_INDEX;

    /* Store the element being removed */
    uint16_t deleted = buffer[index];

    /* Shift elements left */
    for (size_t i = index; i + 1U < *count; ++i)
        buffer[i] = buffer[i + 1U];

    --(*count);

    /* Clear the unused element */
    buffer[*count] = 0U;

    *removed = deleted;

    return ARRAY_SUCCESS;
}

/* Display occupied array elements */
ArrayStatus_t Array_Print(const uint16_t *buffer,
                         size_t capacity,
                         size_t count)
{
    ArrayStatus_t status =
        Array_Validate(buffer, capacity, count);

    if (status != ARRAY_SUCCESS)
        return status;

    if (count == 0U)
        puts("(empty)");

    for (size_t i = 0U; i < count; ++i)
    {
        printf("%u%s", (unsigned)buffer[i],
               i + 1U == count ? "\n" : " ");
    }

    return ARRAY_SUCCESS;
}

/* Test checks remain active even with NDEBUG */
#define CHECK(c) do { \
    if (!(c)) { \
        fprintf(stderr, "Test failed at line %d: %s\n", \
                __LINE__, #c); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

/* Additional verification tests */
static void Array_Test(void)
{
    uint16_t buffer[BUFFER_CAPACITY] = {0U};
    uint16_t snapshot[BUFFER_CAPACITY] = {0U};

    size_t count = 0U;
    uint16_t removed = 999U;

    /* Empty buffer test */
    CHECK(Array_Delete(buffer, BUFFER_CAPACITY, &count,
                       0U, &removed) == ARRAY_EMPTY);

    CHECK(count == 0U && removed == 999U);

    CHECK(memcmp(buffer, snapshot, sizeof(buffer)) == 0);

    /* Insert into empty buffer */
    CHECK(Array_Insert(buffer, BUFFER_CAPACITY, &count,
                       0U, 4095U) == ARRAY_SUCCESS);

    CHECK(count == 1U && buffer[0] == 4095U);

    /* Delete the only element */
    CHECK(Array_Delete(buffer, BUFFER_CAPACITY, &count,
                       0U, &removed) == ARRAY_SUCCESS);

    CHECK(count == 0U && removed == 4095U &&
          buffer[0] == 0U);

    /* Minimum ADC value */
    CHECK(Array_Insert(buffer, BUFFER_CAPACITY, &count,
                       0U, 0U) == ARRAY_SUCCESS);

    memcpy(snapshot, buffer, sizeof(buffer));

    removed = 999U;

    /* Invalid index tests */
    CHECK(Array_Insert(buffer, BUFFER_CAPACITY, &count,
                       2U, 100U) == ARRAY_INVALID_INDEX);

    CHECK(Array_Delete(buffer, BUFFER_CAPACITY, &count,
                       count, &removed) == ARRAY_INVALID_INDEX);

    CHECK(Array_Delete(buffer, BUFFER_CAPACITY, &count,
                       SIZE_MAX, &removed) == ARRAY_INVALID_INDEX);

    CHECK(Array_Insert(buffer, BUFFER_CAPACITY, &count,
                       SIZE_MAX, 100U) == ARRAY_INVALID_INDEX);

    /* Invalid ADC value */
    CHECK(Array_Insert(buffer, BUFFER_CAPACITY, &count,
                       0U, 5000U) == ARRAY_INVALID_VALUE);

    /* NULL pointer tests */
    CHECK(Array_Insert(NULL, BUFFER_CAPACITY, &count,
                       0U, 100U) == ARRAY_NULL_POINTER);

    CHECK(Array_Insert(buffer, BUFFER_CAPACITY, NULL,
                       0U, 100U) == ARRAY_NULL_POINTER);

    CHECK(Array_Delete(NULL, BUFFER_CAPACITY, &count,
                       0U, &removed) == ARRAY_NULL_POINTER);

    CHECK(Array_Delete(buffer, BUFFER_CAPACITY, NULL,
                       0U, &removed) == ARRAY_NULL_POINTER);

    CHECK(Array_Delete(buffer, BUFFER_CAPACITY, &count,
                       0U, NULL) == ARRAY_NULL_POINTER);

    CHECK(Array_Print(NULL, BUFFER_CAPACITY, count)
          == ARRAY_NULL_POINTER);

    /* Invalid size tests */
    CHECK(Array_Insert(buffer, 0U, &count, 0U, 100U)
          == ARRAY_INVALID_SIZE);

    CHECK(Array_Delete(buffer, BUFFER_CAPACITY + 1U, &count,
                       0U, &removed) == ARRAY_INVALID_SIZE);

    size_t invalid_count = BUFFER_CAPACITY + 1U;

    CHECK(Array_Insert(buffer, BUFFER_CAPACITY, &invalid_count,
                       0U, 100U) == ARRAY_INVALID_SIZE);

    CHECK(Array_Delete(buffer, BUFFER_CAPACITY, &invalid_count,
                       0U, &removed) == ARRAY_INVALID_SIZE);

    CHECK(Array_Print(buffer, BUFFER_CAPACITY, invalid_count)
          == ARRAY_INVALID_SIZE);

    CHECK(invalid_count == BUFFER_CAPACITY + 1U);

    /* Verify state preservation */
    CHECK(count == 1U && removed == 999U);

    CHECK(memcmp(buffer, snapshot, sizeof(buffer)) == 0);
}

/* Main application */
int main(void)
{
    uint16_t buffer[BUFFER_CAPACITY] = {
        100U, 200U, 300U, 400U, 500U
    };

    size_t count = 5U;
    uint16_t removed = 0U;
    uint16_t snapshot[BUFFER_CAPACITY];

    puts("--- Array Insertion and Deletion ---\n");

    puts("Original Buffer:");

    CHECK(Array_Print(buffer, BUFFER_CAPACITY, count)
          == ARRAY_SUCCESS);

    printf("Count: %zu | Capacity: %zu\n",
           count, (size_t)BUFFER_CAPACITY);

    /* 1. Insertion operations */
    puts("\n--- Insertion Operations ---\n");

    CHECK(Array_Insert(buffer, BUFFER_CAPACITY, &count,
                       2U, 250U) == ARRAY_SUCCESS);

    puts("Insert 250 at index 2: SUCCESS");

    CHECK(Array_Print(buffer, BUFFER_CAPACITY, count)
          == ARRAY_SUCCESS);

    CHECK(Array_Insert(buffer, BUFFER_CAPACITY, &count,
                       0U, 50U) == ARRAY_SUCCESS);

    puts("\nInsert 50 at index 0: SUCCESS");

    CHECK(Array_Print(buffer, BUFFER_CAPACITY, count)
          == ARRAY_SUCCESS);

    CHECK(Array_Insert(buffer, BUFFER_CAPACITY, &count,
                       count, 600U) == ARRAY_SUCCESS);

    puts("\nInsert 600 at index 7: SUCCESS");

    CHECK(Array_Print(buffer, BUFFER_CAPACITY, count)
          == ARRAY_SUCCESS);

    /* Full buffer verification */
    const uint16_t full[BUFFER_CAPACITY] = {
        50U, 100U, 200U, 250U,
        300U, 400U, 500U, 600U
    };

    CHECK(count == BUFFER_CAPACITY);

    CHECK(memcmp(buffer, full, sizeof(buffer)) == 0);

    CHECK(Array_Insert(buffer, BUFFER_CAPACITY, &count,
                       count, 700U) == ARRAY_FULL);

    puts("\nInsert 700 at index 8: ARRAY_FULL");

    CHECK(count == BUFFER_CAPACITY);

    CHECK(memcmp(buffer, full, sizeof(buffer)) == 0);

    /* 2. Deletion operations */
    puts("\n--- Deletion Operations ---\n");

    const size_t indices[] = {4U, 0U, 5U};

    const uint16_t expected_removed[] = {
        300U, 50U, 600U
    };

    for (size_t i = 0U; i < 3U; ++i)
    {
        CHECK(Array_Delete(buffer, BUFFER_CAPACITY, &count,
                           indices[i], &removed) == ARRAY_SUCCESS);

        CHECK(removed == expected_removed[i]);

        CHECK(count == BUFFER_CAPACITY - i - 1U);

        CHECK(buffer[count] == 0U);

        printf("Delete index %zu: SUCCESS\n", indices[i]);

        printf("Removed Value: %u\n", (unsigned)removed);

        CHECK(Array_Print(buffer, BUFFER_CAPACITY, count)
              == ARRAY_SUCCESS);

        putchar('\n');
    }

    /* Invalid deletion */
    memcpy(snapshot, buffer, sizeof(buffer));

    CHECK(Array_Delete(buffer, BUFFER_CAPACITY, &count,
                       8U, &removed) == ARRAY_INVALID_INDEX);

    puts("Delete index 8: INVALID_INDEX");

    CHECK(count == 5U && removed == 600U);

    CHECK(memcmp(buffer, snapshot, sizeof(buffer)) == 0);

    /* Final buffer verification */
    const uint16_t expected[BUFFER_CAPACITY] = {
        100U, 200U, 250U, 400U, 500U
    };

    CHECK(memcmp(buffer, expected, sizeof(buffer)) == 0);

    /* 3. Final buffer */
    puts("\n--- Final Buffer ---\n");

    CHECK(Array_Print(buffer, BUFFER_CAPACITY, count)
          == ARRAY_SUCCESS);

    printf("Count          : %zu\n", count);

    printf("Capacity       : %zu\n",
           (size_t)BUFFER_CAPACITY);

    printf("Available Slots: %zu\n",
           (size_t)BUFFER_CAPACITY - count);

    /* 4. Additional verification */
    Array_Test();

    puts("\nAll API checks: PASSED");

    puts("Array Operation Status: COMPLETED");

    return EXIT_SUCCESS;
}