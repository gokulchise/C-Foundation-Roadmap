/*
Level 2 — Day 15 — Exercise 137
    Advanced Array Traversal and Bounds Checking

*/

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <inttypes.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE   8U
#define ADC_MAX_VALUE 4095U

/* Array operation status codes */
typedef enum
{
    ARRAY_SUCCESS,
    ARRAY_NULL_POINTER,
    ARRAY_INVALID_INDEX,
    ARRAY_INVALID_SIZE,
    ARRAY_INVALID_VALUE

} ArrayStatus_t;

/* Test checks remain active even with NDEBUG */
#define CHECK(c) do { \
    if (!(c)) { \
        fprintf(stderr, "Test failed at line %d: %s\n", \
                __LINE__, #c); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

/* Validate buffer pointer and logical size */
static ArrayStatus_t Array_Validate(const uint16_t *buffer,
                                    size_t size)
{
    if (buffer == NULL)
        return ARRAY_NULL_POINTER;

    if (size == 0U || size > BUFFER_SIZE)
        return ARRAY_INVALID_SIZE;

    return ARRAY_SUCCESS;
}

/* Read an element safely */
ArrayStatus_t Array_Read(const uint16_t *buffer,
                         size_t size,
                         size_t index,
                         uint16_t *value)
{
    if (value == NULL)
        return ARRAY_NULL_POINTER;

    ArrayStatus_t status = Array_Validate(buffer, size);

    if (status != ARRAY_SUCCESS)
        return status;

    if (index >= size)
        return ARRAY_INVALID_INDEX;

    if (buffer[index] > ADC_MAX_VALUE)
        return ARRAY_INVALID_VALUE;

    *value = buffer[index];

    return ARRAY_SUCCESS;
}

/* Write an element safely */
ArrayStatus_t Array_Write(uint16_t *buffer,
                          size_t size,
                          size_t index,
                          uint16_t value)
{
    ArrayStatus_t status = Array_Validate(buffer, size);

    if (status != ARRAY_SUCCESS)
        return status;

    if (index >= size)
        return ARRAY_INVALID_INDEX;

    if (value > ADC_MAX_VALUE)
        return ARRAY_INVALID_VALUE;

    buffer[index] = value;

    return ARRAY_SUCCESS;
}

/* Validate all samples before processing */
static ArrayStatus_t Array_ValidateSamples(
    const uint16_t *buffer, size_t size)
{
    ArrayStatus_t status = Array_Validate(buffer, size);

    if (status != ARRAY_SUCCESS)
        return status;

    for (size_t i = 0U; i < size; ++i)
    {
        if (buffer[i] > ADC_MAX_VALUE)
            return ARRAY_INVALID_VALUE;
    }

    return ARRAY_SUCCESS;
}

/* Forward traversal using array indexing */
ArrayStatus_t Array_PrintForward(const uint16_t *buffer,
                                 size_t size)
{
    ArrayStatus_t status =
        Array_ValidateSamples(buffer, size);

    if (status != ARRAY_SUCCESS)
        return status;

    for (size_t i = 0U; i < size; ++i)
    {
        printf("%u%s", (unsigned)buffer[i],
               i + 1U == size ? "\n" : " ");
    }

    return ARRAY_SUCCESS;
}

/* Reverse traversal using pointer arithmetic */
ArrayStatus_t Array_PrintReverse(const uint16_t *buffer,
                                 size_t size)
{
    ArrayStatus_t status =
        Array_ValidateSamples(buffer, size);

    if (status != ARRAY_SUCCESS)
        return status;

    const uint16_t *ptr = buffer + size;

    while (ptr != buffer)
    {
        --ptr;

        printf("%u%s", (unsigned)*ptr,
               ptr == buffer ? "\n" : " ");
    }

    return ARRAY_SUCCESS;
}

/* Calculate sum without modifying output on failure */
ArrayStatus_t Array_CalculateSum(const uint16_t *buffer,
                                 size_t size,
                                 uint32_t *sum)
{
    if (sum == NULL)
        return ARRAY_NULL_POINTER;

    ArrayStatus_t status =
        Array_ValidateSamples(buffer, size);

    if (status != ARRAY_SUCCESS)
        return status;

    uint32_t total = 0U;

    for (size_t i = 0U; i < size; ++i)
        total += buffer[i];

    *sum = total;

    return ARRAY_SUCCESS;
}

/* Application and verification */
int main(void)
{
    uint16_t adc_buffer[BUFFER_SIZE] = {
        100U, 500U, 1000U, 1500U,
        2000U, 2500U, 3000U, 4095U
    };

    const uint16_t expected[BUFFER_SIZE] = {
        100U, 500U, 1000U, 2048U,
        2000U, 2500U, 3000U, 4095U
    };

    const size_t indices[] = {0U, 4U, 7U};

    uint16_t value = 0U;
    uint32_t sum = 0U;

    puts("--- Advanced Array Traversal and Bounds Checking ---");

    /* 1. Display original buffer */
    puts("\nOriginal Buffer:");

    CHECK(Array_PrintForward(adc_buffer, BUFFER_SIZE)
          == ARRAY_SUCCESS);

    /* 2. Array read operations */
    puts("\n--- Array Read Operations ---");

    for (size_t i = 0U;
         i < sizeof(indices) / sizeof(indices[0]); ++i)
    {
        CHECK(Array_Read(adc_buffer, BUFFER_SIZE,
                         indices[i], &value)
              == ARRAY_SUCCESS);

        CHECK(value == expected[indices[i]]);

        printf("Index %zu : %u\n",
               indices[i], (unsigned)value);
    }

    CHECK(Array_Read(adc_buffer, BUFFER_SIZE, 8U, &value)
          == ARRAY_INVALID_INDEX);

    puts("Index 8 : INVALID_INDEX");

    /* 3. Array write operations */
    puts("\n--- Array Write Operations ---");

    CHECK(Array_Write(adc_buffer, BUFFER_SIZE, 3U, 2048U)
          == ARRAY_SUCCESS);

    puts("Write 2048 at index 3 : SUCCESS");

    CHECK(Array_Write(adc_buffer, BUFFER_SIZE, 5U, 5000U)
          == ARRAY_INVALID_VALUE);

    puts("Write 5000 at index 5 : INVALID_VALUE");

    CHECK(Array_Write(adc_buffer, BUFFER_SIZE, 8U, 100U)
          == ARRAY_INVALID_INDEX);

    puts("Write 100 at index 8  : INVALID_INDEX");

    CHECK(memcmp(adc_buffer, expected,
                 sizeof(adc_buffer)) == 0);

    /* 4. Forward traversal */
    puts("\n--- Forward Traversal ---");

    CHECK(Array_PrintForward(adc_buffer, BUFFER_SIZE)
          == ARRAY_SUCCESS);

    /* 5. Reverse traversal */
    puts("\n--- Reverse Traversal ---");

    CHECK(Array_PrintReverse(adc_buffer, BUFFER_SIZE)
          == ARRAY_SUCCESS);

    /* 6. Array analysis */
    CHECK(Array_CalculateSum(adc_buffer, BUFFER_SIZE, &sum)
          == ARRAY_SUCCESS && sum == 15243U);

    puts("\n--- Array Analysis ---");

    printf("Number of Elements : %zu\n",
           (size_t)BUFFER_SIZE);

    printf("Total Sum          : %" PRIu32 "\n", sum);

    printf("Buffer Memory      : %zu bytes\n",
           sizeof(adc_buffer));

    /* 7. Additional boundary and failure tests */
    value = 123U;

    CHECK(Array_Read(adc_buffer, BUFFER_SIZE,
                     SIZE_MAX, &value)
          == ARRAY_INVALID_INDEX);

    CHECK(Array_Read(adc_buffer, 0U, 0U, &value)
          == ARRAY_INVALID_SIZE);

    CHECK(Array_Read(adc_buffer, BUFFER_SIZE, 0U, NULL)
          == ARRAY_NULL_POINTER);

    CHECK(Array_Read(NULL, BUFFER_SIZE, 0U, &value)
          == ARRAY_NULL_POINTER);

    CHECK(value == 123U);

    /* Invalid write tests */
    CHECK(Array_Write(adc_buffer, BUFFER_SIZE + 1U,
                      0U, 0U)
          == ARRAY_INVALID_SIZE);

    CHECK(Array_Write(NULL, BUFFER_SIZE, 0U, 0U)
          == ARRAY_NULL_POINTER);

    CHECK(memcmp(adc_buffer, expected,
                 sizeof(adc_buffer)) == 0);

    /* Invalid traversal and sum tests */
    CHECK(Array_PrintForward(NULL, BUFFER_SIZE)
          == ARRAY_NULL_POINTER);

    CHECK(Array_PrintReverse(adc_buffer, 0U)
          == ARRAY_INVALID_SIZE);

    CHECK(Array_CalculateSum(adc_buffer, BUFFER_SIZE, NULL)
          == ARRAY_NULL_POINTER);

    CHECK(Array_CalculateSum(adc_buffer,
                             BUFFER_SIZE + 1U, &sum)
          == ARRAY_INVALID_SIZE && sum == 15243U);

    /* Invalid ADC data already present in buffer */
    const uint16_t invalid[] = {5000U};

    CHECK(Array_Read(invalid, 1U, 0U, &value)
          == ARRAY_INVALID_VALUE && value == 123U);

    CHECK(Array_PrintForward(invalid, 1U)
          == ARRAY_INVALID_VALUE);

    CHECK(Array_PrintReverse(invalid, 1U)
          == ARRAY_INVALID_VALUE);

    CHECK(Array_CalculateSum(invalid, 1U, &sum)
          == ARRAY_INVALID_VALUE && sum == 15243U);

    /* Single-element buffer test */
    puts("\nSingle-element traversal (forward/reverse):");

    CHECK(Array_PrintForward(adc_buffer, 1U)
          == ARRAY_SUCCESS);

    CHECK(Array_PrintReverse(adc_buffer, 1U)
          == ARRAY_SUCCESS);

    CHECK(Array_CalculateSum(adc_buffer, 1U, &sum)
          == ARRAY_SUCCESS && sum == 100U);

    puts("\nAll API checks: PASSED");

    puts("Array Operation Status: COMPLETED");

    return EXIT_SUCCESS;
}