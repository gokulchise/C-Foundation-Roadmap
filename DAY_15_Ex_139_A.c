/*

Level 2 — Day 15
Exercise 139: Array Rotation and Circular Indexing

Concepts: Left rotation, right rotation, modulo arithmetic, circular indexing and in-place array manipulation.


1. Objective
Develop a C program to rotate an ADC sample array left or right and access its elements using circular indexing without exceeding array boundaries.

*/

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 8U

/* Array operation status codes */
typedef enum
{
    ARRAY_SUCCESS,
    ARRAY_NULL_POINTER,
    ARRAY_INVALID_SIZE

} ArrayStatus_t;

/* Validate array pointer and size */
static ArrayStatus_t Array_Validate(const uint16_t *buffer,
                                    size_t size)
{
    if (buffer == NULL)
        return ARRAY_NULL_POINTER;

    if (size == 0U || size > BUFFER_SIZE)
        return ARRAY_INVALID_SIZE;

    return ARRAY_SUCCESS;
}

/* Reverse a segment in place */
static void Array_Reverse(uint16_t *buffer, size_t size)
{
    for (size_t i = 0U; i < size / 2U; ++i)
    {
        size_t j = size - 1U - i;

        uint16_t temp = buffer[i];

        buffer[i] = buffer[j];

        buffer[j] = temp;
    }
}

/* Rotate array left */
ArrayStatus_t Array_RotateLeft(uint16_t *buffer,
                              size_t size, size_t steps)
{
    ArrayStatus_t status = Array_Validate(buffer, size);

    if (status != ARRAY_SUCCESS)
        return status;

    /* Normalize rotation steps */
    steps %= size;

    if (steps == 0U)
        return ARRAY_SUCCESS;

    /* Three-step reversal algorithm */
    Array_Reverse(buffer, steps);

    Array_Reverse(buffer + steps, size - steps);

    Array_Reverse(buffer, size);

    return ARRAY_SUCCESS;
}

/* Rotate array right */
ArrayStatus_t Array_RotateRight(uint16_t *buffer,
                               size_t size, size_t steps)
{
    ArrayStatus_t status = Array_Validate(buffer, size);

    if (status != ARRAY_SUCCESS)
        return status;

    steps %= size;

    return Array_RotateLeft(buffer, size, size - steps);
}

/* Read array using circular indexing */
ArrayStatus_t Array_CircularRead(const uint16_t *buffer,
                                size_t size, size_t index,
                                uint16_t *value)
{
    if (value == NULL)
        return ARRAY_NULL_POINTER;

    ArrayStatus_t status = Array_Validate(buffer, size);

    if (status != ARRAY_SUCCESS)
        return status;

    *value = buffer[index % size];

    return ARRAY_SUCCESS;
}

/* Display array elements */
ArrayStatus_t Array_Print(const uint16_t *buffer,
                         size_t size)
{
    ArrayStatus_t status = Array_Validate(buffer, size);

    if (status != ARRAY_SUCCESS)
        return status;

    for (size_t i = 0U; i < size; ++i)
    {
        printf("%u%s", (unsigned)buffer[i],
               i + 1U == size ? "\n" : " ");
    }

    return ARRAY_SUCCESS;
}

/* Verification macro */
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
    uint16_t buffer[BUFFER_SIZE] = {
        100U, 200U, 300U, 400U,
        500U, 600U, 700U, 800U
    };

    uint16_t single = 100U;
    uint16_t value = 999U;

    /* Verify all supported lengths and step counts */
    for (size_t n = 1U; n <= BUFFER_SIZE; ++n)
    {
        for (size_t k = 0U; k <= 2U * n; ++k)
        {
            CHECK(Array_RotateLeft(buffer, n, k)
                  == ARRAY_SUCCESS);

            for (size_t i = 0U; i < n; ++i)
                CHECK(buffer[i] ==
                      100U * ((i + k) % n + 1U));

            CHECK(Array_RotateRight(buffer, n, k)
                  == ARRAY_SUCCESS);

            for (size_t i = 0U; i < BUFFER_SIZE; ++i)
                CHECK(buffer[i] == 100U * (i + 1U));
        }
    }

    /* Maximum rotation step test */
    CHECK(Array_RotateLeft(buffer, BUFFER_SIZE, SIZE_MAX)
          == ARRAY_SUCCESS);

    for (size_t i = 0U; i < BUFFER_SIZE; ++i)
    {
        CHECK(buffer[i] ==
              100U * ((i + SIZE_MAX % BUFFER_SIZE)
                      % BUFFER_SIZE + 1U));
    }

    CHECK(Array_RotateRight(buffer, BUFFER_SIZE, SIZE_MAX)
          == ARRAY_SUCCESS);

    /* Single-element array test */
    CHECK(Array_RotateLeft(&single, 1U, SIZE_MAX)
          == ARRAY_SUCCESS);

    CHECK(Array_RotateRight(&single, 1U, SIZE_MAX)
          == ARRAY_SUCCESS);

    CHECK(single == 100U);

    /* Maximum circular index test */
    CHECK(Array_CircularRead(buffer, BUFFER_SIZE,
                             SIZE_MAX, &value)
          == ARRAY_SUCCESS);

    CHECK(value == buffer[SIZE_MAX % BUFFER_SIZE]);

    value = 999U;

    /* NULL pointer tests */
    CHECK(Array_RotateLeft(NULL, BUFFER_SIZE, 1U)
          == ARRAY_NULL_POINTER);

    CHECK(Array_RotateRight(NULL, BUFFER_SIZE, 1U)
          == ARRAY_NULL_POINTER);

    CHECK(Array_CircularRead(NULL, BUFFER_SIZE, 0U, &value)
          == ARRAY_NULL_POINTER);

    CHECK(Array_CircularRead(buffer, BUFFER_SIZE, 0U, NULL)
          == ARRAY_NULL_POINTER);

    CHECK(Array_Print(NULL, BUFFER_SIZE)
          == ARRAY_NULL_POINTER);

    /* Invalid size tests */
    CHECK(Array_RotateLeft(buffer, 0U, 1U)
          == ARRAY_INVALID_SIZE);

    CHECK(Array_RotateRight(buffer, 9U, 1U)
          == ARRAY_INVALID_SIZE);

    CHECK(Array_CircularRead(buffer, 0U, 0U, &value)
          == ARRAY_INVALID_SIZE);

    CHECK(Array_CircularRead(buffer, 9U, 0U, &value)
          == ARRAY_INVALID_SIZE);

    CHECK(Array_Print(buffer, 0U)
          == ARRAY_INVALID_SIZE);

    /* Verify state preservation */
    CHECK(value == 999U);

    for (size_t i = 0U; i < BUFFER_SIZE; ++i)
        CHECK(buffer[i] == 100U * (i + 1U));
}

/* Main application */
int main(void)
{
    uint16_t buffer[BUFFER_SIZE] = {
        100U, 200U, 300U, 400U,
        500U, 600U, 700U, 800U
    };

    const uint16_t left[] = {
        400U, 500U, 600U, 700U,
        800U, 100U, 200U, 300U
    };

    const uint16_t right[] = {
        200U, 300U, 400U, 500U,
        600U, 700U, 800U, 100U
    };

    const size_t indices[] = {
        0U, 7U, 8U, 10U, 17U
    };

    const uint16_t expected[] = {
        200U, 100U, 200U, 400U, 300U
    };

    uint16_t value = 0U;

    puts("--- Array Rotation and Circular Indexing ---\n");

    /* 1. Original buffer */
    puts("Original Buffer:");

    CHECK(Array_Print(buffer, BUFFER_SIZE)
          == ARRAY_SUCCESS);

    /* 2. Left rotation */
    puts("\n--- Left Rotation ---\n");

    puts("Rotation Steps: 3");

    CHECK(Array_RotateLeft(buffer, BUFFER_SIZE, 3U)
          == ARRAY_SUCCESS);

    CHECK(memcmp(buffer, left, sizeof(buffer)) == 0);

    CHECK(Array_Print(buffer, BUFFER_SIZE)
          == ARRAY_SUCCESS);

    /* 3. Right rotation */
    puts("\n--- Right Rotation ---\n");

    puts("Rotation Steps: 2");

    CHECK(Array_RotateRight(buffer, BUFFER_SIZE, 2U)
          == ARRAY_SUCCESS);

    CHECK(memcmp(buffer, right, sizeof(buffer)) == 0);

    CHECK(Array_Print(buffer, BUFFER_SIZE)
          == ARRAY_SUCCESS);

    /* 4. Circular indexing */
    puts("\n--- Circular Indexing ---\n");

    puts("Requested Index : Actual Index : Value");

    for (size_t i = 0U;
         i < sizeof(indices) / sizeof(indices[0]); ++i)
    {
        CHECK(Array_CircularRead(buffer, BUFFER_SIZE,
                                 indices[i], &value)
              == ARRAY_SUCCESS);

        CHECK(value == expected[i]);

        printf("%-16zu: %-13zu: %u\n",
               indices[i],
               indices[i] % BUFFER_SIZE,
               (unsigned)value);
    }

    /* 5. Large rotation */
    puts("\n--- Large Rotation ---\n");

    puts("Left Rotation Steps : 10");

    printf("Effective Steps     : %zu\n\n",
           (size_t)10U % BUFFER_SIZE);

    CHECK(Array_RotateLeft(buffer, BUFFER_SIZE, 10U)
          == ARRAY_SUCCESS);

    CHECK(memcmp(buffer, left, sizeof(buffer)) == 0);

    CHECK(Array_Print(buffer, BUFFER_SIZE)
          == ARRAY_SUCCESS);

    /* 6. Additional verification */
    Array_Test();

    puts("\nAll API checks: PASSED");

    puts("Array Rotation Status: COMPLETED");

    return EXIT_SUCCESS;
}