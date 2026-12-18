/*

Level 2 — Day 15
Exercise 140: Two-Dimensional Arrays and Memory Layout

Concepts: Two-dimensional arrays, row-major memory layout, nested loops, element addressing and bounds checking.


1. Objective
Develop a C program to store, access, modify and traverse multi-channel ADC measurements using a two-dimensional array and understand its physical memory layout.

*/

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>

#define CHANNEL_COUNT       3U
#define SAMPLES_PER_CHANNEL 4U
#define ADC_MAX_VALUE       4095U

_Static_assert(CHAR_BIT == 8, "Requires 8-bit bytes");

/* Array operation status codes */
typedef enum
{
    ARRAY_SUCCESS,
    ARRAY_NULL_POINTER,
    ARRAY_INVALID_CHANNEL,
    ARRAY_INVALID_SAMPLE,
    ARRAY_INVALID_VALUE

} ArrayStatus_t;

/* Multi-channel ADC buffer */
static uint16_t adc_buffer[CHANNEL_COUNT][SAMPLES_PER_CHANNEL] = {
    {100U, 200U, 300U, 400U},
    {500U, 600U, 700U, 800U},
    {900U, 1000U, 1100U, 1200U}
};

/* Validate channel and sample indices */
static ArrayStatus_t Array2D_Validate(size_t channel,
                                      size_t sample)
{
    if (channel >= CHANNEL_COUNT)
        return ARRAY_INVALID_CHANNEL;

    if (sample >= SAMPLES_PER_CHANNEL)
        return ARRAY_INVALID_SAMPLE;

    return ARRAY_SUCCESS;
}

/* Read one ADC sample */
ArrayStatus_t Array2D_Read(
    uint16_t buffer[][SAMPLES_PER_CHANNEL],
    size_t channel, size_t sample, uint16_t *value)
{
    if (buffer == NULL || value == NULL)
        return ARRAY_NULL_POINTER;

    ArrayStatus_t status = Array2D_Validate(channel, sample);

    if (status != ARRAY_SUCCESS)
        return status;

    if (buffer[channel][sample] > ADC_MAX_VALUE)
        return ARRAY_INVALID_VALUE;

    *value = buffer[channel][sample];

    return ARRAY_SUCCESS;
}

/* Write one ADC sample */
ArrayStatus_t Array2D_Write(
    uint16_t buffer[][SAMPLES_PER_CHANNEL],
    size_t channel, size_t sample, uint16_t value)
{
    if (buffer == NULL)
        return ARRAY_NULL_POINTER;

    ArrayStatus_t status = Array2D_Validate(channel, sample);

    if (status != ARRAY_SUCCESS)
        return status;

    if (value > ADC_MAX_VALUE)
        return ARRAY_INVALID_VALUE;

    buffer[channel][sample] = value;

    return ARRAY_SUCCESS;
}

/* Print all channels using nested loops */
ArrayStatus_t Array2D_Print(
    uint16_t buffer[][SAMPLES_PER_CHANNEL])
{
    if (buffer == NULL)
        return ARRAY_NULL_POINTER;

    /* Validate all samples before printing */
    for (size_t row = 0U; row < CHANNEL_COUNT; ++row)
        for (size_t col = 0U; col < SAMPLES_PER_CHANNEL; ++col)
            if (buffer[row][col] > ADC_MAX_VALUE)
                return ARRAY_INVALID_VALUE;

    for (size_t row = 0U; row < CHANNEL_COUNT; ++row)
    {
        printf("Channel %zu:", row);

        for (size_t col = 0U; col < SAMPLES_PER_CHANNEL; ++col)
            printf(" %u", (unsigned)buffer[row][col]);

        putchar('\n');
    }

    return ARRAY_SUCCESS;
}

/* Calculate an element's byte offset */
ArrayStatus_t Array2D_GetOffset(
    size_t channel, size_t sample, size_t *offset)
{
    if (offset == NULL)
        return ARRAY_NULL_POINTER;

    ArrayStatus_t status = Array2D_Validate(channel, sample);

    if (status != ARRAY_SUCCESS)
        return status;

    *offset = (channel * SAMPLES_PER_CHANNEL + sample)
              * sizeof(uint16_t);

    return ARRAY_SUCCESS;
}

/* Always-active test check */
#define CHECK(c) do { \
    if (!(c)) { \
        fprintf(stderr, "Test failed at line %d: %s\n", \
                __LINE__, #c); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

/* Display and verify actual memory layout */
void Array2D_PrintMemoryLayout(void)
{
    size_t offset = 0U;

    const unsigned char *base = (const unsigned char *)&adc_buffer;

    puts("Element    Value    Byte Offset");

    for (size_t row = 0U; row < CHANNEL_COUNT; ++row)
    {
        for (size_t col = 0U; col < SAMPLES_PER_CHANNEL; ++col)
        {
            CHECK(Array2D_GetOffset(row, col, &offset)
                  == ARRAY_SUCCESS);

            /* Verify calculated offset against actual address */
            CHECK((const void *)(base + offset) ==
                  (const void *)&adc_buffer[row][col]);

            printf("[%zu][%zu]     %-9u%zu\n", row, col,
                   (unsigned)adc_buffer[row][col], offset);
        }
    }
}

/* Additional verification tests */
static void Array2D_Test(void)
{
    const uint16_t expected[CHANNEL_COUNT][SAMPLES_PER_CHANNEL] = {
        {100U, 200U, 300U, 400U},
        {500U, 600U, 2048U, 800U},
        {900U, 1000U, 1100U, 1200U}
    };

    uint16_t value = 999U;
    size_t offset = 99U;

    /* Invalid index and NULL pointer tests */
    CHECK(Array2D_Read(adc_buffer, SIZE_MAX, 0U, &value)
          == ARRAY_INVALID_CHANNEL);

    CHECK(Array2D_Read(adc_buffer, 0U, SIZE_MAX, &value)
          == ARRAY_INVALID_SAMPLE);

    CHECK(Array2D_Read(NULL, 0U, 0U, &value)
          == ARRAY_NULL_POINTER);

    CHECK(Array2D_Read(adc_buffer, 0U, 0U, NULL)
          == ARRAY_NULL_POINTER);

    CHECK(value == 999U);

    /* Invalid write tests */
    CHECK(Array2D_Write(NULL, 0U, 0U, 100U)
          == ARRAY_NULL_POINTER);

    CHECK(Array2D_Write(adc_buffer, 0U, 4U, 100U)
          == ARRAY_INVALID_SAMPLE);

    CHECK(Array2D_Write(adc_buffer, SIZE_MAX, 0U, 100U)
          == ARRAY_INVALID_CHANNEL);

    CHECK(Array2D_Print(NULL) == ARRAY_NULL_POINTER);

    /* Verify buffer preservation */
    CHECK(memcmp(adc_buffer, expected, sizeof(adc_buffer)) == 0);

    /* Offset validation tests */
    CHECK(Array2D_GetOffset(3U, 0U, &offset)
          == ARRAY_INVALID_CHANNEL);

    CHECK(Array2D_GetOffset(0U, 4U, &offset)
          == ARRAY_INVALID_SAMPLE);

    CHECK(Array2D_GetOffset(0U, 0U, NULL)
          == ARRAY_NULL_POINTER);

    CHECK(offset == 99U);

    CHECK(Array2D_GetOffset(2U, 3U, &offset)
          == ARRAY_SUCCESS && offset == 22U);

    /* Test ADC boundary values */
    CHECK(Array2D_Write(adc_buffer, 0U, 0U, 0U)
          == ARRAY_SUCCESS);

    CHECK(Array2D_Write(adc_buffer, 0U, 0U, 4095U)
          == ARRAY_SUCCESS);

    /* Restore original value */
    CHECK(Array2D_Write(adc_buffer, 0U, 0U, 100U)
          == ARRAY_SUCCESS);

    CHECK(memcmp(adc_buffer, expected, sizeof(adc_buffer)) == 0);
}

/* Main application */
int main(void)
{
    uint16_t value = 0U;

    const size_t channels[] = {0U, 1U, 2U};
    const size_t samples[] = {2U, 3U, 0U};
    const uint16_t expected[] = {300U, 800U, 900U};

    puts("--- Two-Dimensional Arrays and Memory Layout ---\n");

    /* 1. Original buffer */
    puts("Original ADC Buffer:\n");

    CHECK(Array2D_Print(adc_buffer) == ARRAY_SUCCESS);

    /* 2. Read operations */
    puts("\n--- Array Read Operations ---\n");

    for (size_t i = 0U; i < 3U; ++i)
    {
        CHECK(Array2D_Read(adc_buffer, channels[i], samples[i],
                           &value) == ARRAY_SUCCESS);

        CHECK(value == expected[i]);

        printf("Channel %zu, Sample %zu: %u\n",
               channels[i], samples[i], (unsigned)value);
    }

    CHECK(Array2D_Read(adc_buffer, 3U, 0U, &value)
          == ARRAY_INVALID_CHANNEL);

    puts("Channel 3, Sample 0: INVALID_CHANNEL");

    CHECK(Array2D_Read(adc_buffer, 1U, 4U, &value)
          == ARRAY_INVALID_SAMPLE);

    puts("Channel 1, Sample 4: INVALID_SAMPLE");

    CHECK(value == 900U);

    /* 3. Write operations */
    puts("\n--- Array Write Operations ---\n");

    CHECK(Array2D_Write(adc_buffer, 1U, 2U, 2048U)
          == ARRAY_SUCCESS);

    puts("Write 2048 at [1][2]: SUCCESS");

    CHECK(Array2D_Write(adc_buffer, 0U, 1U, 5000U)
          == ARRAY_INVALID_VALUE);

    puts("Write 5000 at [0][1]: INVALID_VALUE");

    CHECK(Array2D_Write(adc_buffer, 3U, 0U, 100U)
          == ARRAY_INVALID_CHANNEL);

    puts("Write 100 at [3][0] : INVALID_CHANNEL");

    /* 4. Updated buffer */
    puts("\n--- Updated ADC Buffer ---\n");

    CHECK(Array2D_Print(adc_buffer) == ARRAY_SUCCESS);

    /* 5. Memory layout */
    puts("\n--- Memory Layout ---\n");

    Array2D_PrintMemoryLayout();

    /* 6. Memory analysis */
    puts("\n--- Memory Analysis ---\n");

    printf("Number of Channels : %zu\n",
           (size_t)CHANNEL_COUNT);

    printf("Samples per Channel: %zu\n",
           (size_t)SAMPLES_PER_CHANNEL);

    printf("Total Elements     : %zu\n",
           sizeof(adc_buffer) / sizeof(uint16_t));

    printf("Element Size       : %zu bytes\n",
           sizeof(uint16_t));

    printf("Row Size           : %zu bytes\n",
           sizeof(adc_buffer[0]));

    printf("Total Buffer Size  : %zu bytes\n",
           sizeof(adc_buffer));

    /* 7. Additional verification */
    Array2D_Test();

    puts("\nAll API checks: PASSED");

    puts("2D Array Status: COMPLETED");

    return EXIT_SUCCESS;
}