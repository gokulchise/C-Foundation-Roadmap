/*

Level 2 — Day 15
Exercise 141: Passing Multidimensional Arrays to Functions

Concepts: Pointer-to-array, array parameter decay, function interfaces, row pointers and bounds checking.


1. Objective
Develop reusable functions that accept multidimensional ADC arrays using pointer-to-array parameters and perform channel-wise data processing.

*/

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <inttypes.h>
#include <string.h>
#include <stdlib.h>

#define CHANNEL_COUNT       3U
#define SAMPLES_PER_CHANNEL 4U
#define ADC_MAX_VALUE       4095U

/* Array operation status codes */
typedef enum
{
    ARRAY_SUCCESS,
    ARRAY_NULL_POINTER,
    ARRAY_INVALID_SIZE,
    ARRAY_INVALID_CHANNEL,
    ARRAY_INVALID_SAMPLE,
    ARRAY_INVALID_VALUE

} ArrayStatus_t;

/* Validate buffer and row count */
static ArrayStatus_t Array2D_Validate(
    uint16_t (*buffer)[SAMPLES_PER_CHANNEL],
    size_t rows)
{
    if (buffer == NULL)
        return ARRAY_NULL_POINTER;

    if (rows == 0U || rows > CHANNEL_COUNT)
        return ARRAY_INVALID_SIZE;

    return ARRAY_SUCCESS;
}

/* Calculate sum of a rectangular region */
static ArrayStatus_t Array2D_SumRegion(
    uint16_t (*buffer)[SAMPLES_PER_CHANNEL],
    size_t first_row, size_t end_row,
    size_t first_col, size_t end_col,
    uint32_t *sum)
{
    uint32_t total = 0U;

    for (size_t r = first_row; r < end_row; ++r)
    {
        for (size_t c = first_col; c < end_col; ++c)
        {
            if (buffer[r][c] > ADC_MAX_VALUE)
                return ARRAY_INVALID_VALUE;

            total += buffer[r][c];
        }
    }

    *sum = total;

    return ARRAY_SUCCESS;
}

/* Calculate total array sum */
ArrayStatus_t Array2D_TotalSum(
    uint16_t (*buffer)[SAMPLES_PER_CHANNEL],
    size_t rows,
    uint32_t *sum)
{
    if (sum == NULL)
        return ARRAY_NULL_POINTER;

    ArrayStatus_t status = Array2D_Validate(buffer, rows);

    if (status != ARRAY_SUCCESS)
        return status;

    return Array2D_SumRegion(buffer, 0U, rows, 0U,
                             SAMPLES_PER_CHANNEL, sum);
}

/* Calculate individual row sum */
ArrayStatus_t Array2D_RowSum(
    uint16_t (*buffer)[SAMPLES_PER_CHANNEL],
    size_t rows,
    size_t channel,
    uint32_t *sum)
{
    if (sum == NULL)
        return ARRAY_NULL_POINTER;

    ArrayStatus_t status = Array2D_Validate(buffer, rows);

    if (status != ARRAY_SUCCESS)
        return status;

    if (channel >= rows)
        return ARRAY_INVALID_CHANNEL;

    return Array2D_SumRegion(buffer, channel, channel + 1U,
                             0U, SAMPLES_PER_CHANNEL, sum);
}

/* Calculate individual column sum */
ArrayStatus_t Array2D_ColumnSum(
    uint16_t (*buffer)[SAMPLES_PER_CHANNEL],
    size_t rows,
    size_t sample,
    uint32_t *sum)
{
    if (sum == NULL)
        return ARRAY_NULL_POINTER;

    ArrayStatus_t status = Array2D_Validate(buffer, rows);

    if (status != ARRAY_SUCCESS)
        return status;

    if (sample >= SAMPLES_PER_CHANNEL)
        return ARRAY_INVALID_SAMPLE;

    return Array2D_SumRegion(buffer, 0U, rows,
                             sample, sample + 1U, sum);
}

/* Display multidimensional array */
ArrayStatus_t Array2D_Print(
    uint16_t (*buffer)[SAMPLES_PER_CHANNEL],
    size_t rows)
{
    uint32_t unused;

    ArrayStatus_t status =
        Array2D_TotalSum(buffer, rows, &unused);

    if (status != ARRAY_SUCCESS)
        return status;

    for (size_t r = 0U; r < rows; ++r)
    {
        printf("Channel %zu:", r);

        for (size_t c = 0U; c < SAMPLES_PER_CHANNEL; ++c)
            printf(" %u", (unsigned)buffer[r][c]);

        putchar('\n');
    }

    return ARRAY_SUCCESS;
}

/* Retrieve pointer to an individual row */
ArrayStatus_t Array2D_GetRow(
    uint16_t (*buffer)[SAMPLES_PER_CHANNEL],
    size_t rows,
    size_t channel,
    uint16_t (**row)[SAMPLES_PER_CHANNEL])
{
    if (row == NULL)
        return ARRAY_NULL_POINTER;

    ArrayStatus_t status = Array2D_Validate(buffer, rows);

    if (status != ARRAY_SUCCESS)
        return status;

    if (channel >= rows)
        return ARRAY_INVALID_CHANNEL;

    /* Returning an address does not process sample values. */
    *row = &buffer[channel];

    return ARRAY_SUCCESS;
}

/* Copy multidimensional array */
ArrayStatus_t Array2D_Copy(
    uint16_t (*source)[SAMPLES_PER_CHANNEL],
    uint16_t (*destination)[SAMPLES_PER_CHANNEL],
    size_t rows)
{
    if (destination == NULL)
        return ARRAY_NULL_POINTER;

    uint32_t unused;

    ArrayStatus_t status =
        Array2D_TotalSum(source, rows, &unused);

    if (status != ARRAY_SUCCESS)
        return status;

    /* Source and destination must not overlap. */
    memcpy(destination, source, rows * sizeof(*source));

    return ARRAY_SUCCESS;
}

/* Always-active verification macro */
#define CHECK(c) do { \
    if (!(c)) { \
        fprintf(stderr, "Test failed at line %d: %s\n", \
                __LINE__, #c); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

/* Additional verification tests */
static void Array2D_Test(
    uint16_t (*buffer)[SAMPLES_PER_CHANNEL])
{
    uint32_t sum = 999U;

    uint16_t (*row)[SAMPLES_PER_CHANNEL] = NULL;

    uint16_t invalid[1][SAMPLES_PER_CHANNEL] = {
        {0U, 4095U, 5000U, 100U}
    };

    uint16_t dest[1][SAMPLES_PER_CHANNEL] = {
        {1U, 2U, 3U, 4U}
    };

    const uint16_t expected[] = {1U, 2U, 3U, 4U};

    /* Invalid channel and sample tests */
    CHECK(Array2D_RowSum(buffer, 3U, SIZE_MAX, &sum)
          == ARRAY_INVALID_CHANNEL);

    CHECK(Array2D_ColumnSum(buffer, 3U, 4U, &sum)
          == ARRAY_INVALID_SAMPLE);

    /* Invalid size tests */
    CHECK(Array2D_TotalSum(buffer, 0U, &sum)
          == ARRAY_INVALID_SIZE);

    CHECK(Array2D_TotalSum(buffer, 4U, &sum)
          == ARRAY_INVALID_SIZE);

    /* NULL pointer tests */
    CHECK(Array2D_TotalSum(NULL, 3U, &sum)
          == ARRAY_NULL_POINTER);

    CHECK(Array2D_TotalSum(buffer, 3U, NULL)
          == ARRAY_NULL_POINTER);

    /* Invalid ADC value tests */
    CHECK(Array2D_RowSum(invalid, 1U, 0U, &sum)
          == ARRAY_INVALID_VALUE);

    CHECK(Array2D_ColumnSum(invalid, 1U, 2U, &sum)
          == ARRAY_INVALID_VALUE);

    CHECK(Array2D_TotalSum(invalid, 1U, &sum)
          == ARRAY_INVALID_VALUE);

    /* Output preservation */
    CHECK(sum == 999U);

    CHECK(Array2D_Print(invalid, 1U)
          == ARRAY_INVALID_VALUE);

    CHECK(Array2D_Print(NULL, 3U)
          == ARRAY_NULL_POINTER);

    /* Row pointer validation */
    CHECK(Array2D_GetRow(buffer, 3U, 3U, &row)
          == ARRAY_INVALID_CHANNEL && row == NULL);

    CHECK(Array2D_GetRow(buffer, 3U, 0U, NULL)
          == ARRAY_NULL_POINTER);

    /* Copy validation */
    CHECK(Array2D_Copy(invalid, dest, 1U)
          == ARRAY_INVALID_VALUE);

    CHECK(Array2D_Copy(NULL, dest, 1U)
          == ARRAY_NULL_POINTER);

    CHECK(Array2D_Copy(buffer, NULL, 1U)
          == ARRAY_NULL_POINTER);

    CHECK(memcmp(dest[0], expected, sizeof(expected)) == 0);

    /* Valid one-row processing, including ADC limits */
    CHECK(Array2D_ColumnSum(invalid, 1U, 1U, &sum)
          == ARRAY_SUCCESS && sum == 4095U);

    invalid[0][2] = 0U;

    CHECK(Array2D_TotalSum(invalid, 1U, &sum)
          == ARRAY_SUCCESS && sum == 4195U);

    CHECK(Array2D_Copy(invalid, dest, 1U)
          == ARRAY_SUCCESS);

    CHECK(memcmp(dest, invalid, sizeof(dest)) == 0);
}

/* Main application */
int main(void)
{
    uint16_t adc_buffer[CHANNEL_COUNT][SAMPLES_PER_CHANNEL] = {
        {100U, 200U, 300U, 400U},
        {500U, 600U, 700U, 800U},
        {900U, 1000U, 1100U, 1200U}
    };

    uint16_t copy[CHANNEL_COUNT][SAMPLES_PER_CHANNEL] = {0};

    uint16_t (*row)[SAMPLES_PER_CHANNEL] = NULL;

    const uint32_t row_sums[] = {
        1000U, 2600U, 4200U
    };

    const uint32_t col_sums[] = {
        1500U, 1800U, 2100U, 2400U
    };

    uint32_t sum = 0U;

    puts("--- Passing Multidimensional Arrays to Functions ---\n");

    /* 1. Original buffer */
    puts("Original ADC Buffer:\n");

    CHECK(Array2D_Print(adc_buffer, CHANNEL_COUNT)
          == ARRAY_SUCCESS);

    /* 2. Row sums */
    puts("\n--- Row Sum ---\n");

    for (size_t r = 0U; r < CHANNEL_COUNT; ++r)
    {
        CHECK(Array2D_RowSum(adc_buffer, CHANNEL_COUNT, r, &sum)
              == ARRAY_SUCCESS && sum == row_sums[r]);

        printf("Channel %zu: %" PRIu32 "\n", r, sum);
    }

    /* 3. Column sums */
    puts("\n--- Column Sum ---\n");

    for (size_t c = 0U; c < SAMPLES_PER_CHANNEL; ++c)
    {
        CHECK(Array2D_ColumnSum(adc_buffer, CHANNEL_COUNT, c, &sum)
              == ARRAY_SUCCESS && sum == col_sums[c]);

        printf("Sample %zu: %" PRIu32 "\n", c, sum);
    }

    /* 4. Total sum */
    puts("\n--- Total Sum ---\n");

    CHECK(Array2D_TotalSum(adc_buffer, CHANNEL_COUNT, &sum)
          == ARRAY_SUCCESS && sum == 7800U);

    printf("Total ADC Sum: %" PRIu32 "\n", sum);

    /* 5. Retrieve row pointer */
    puts("\n--- Row Pointer Access ---\n");

    CHECK(Array2D_GetRow(adc_buffer, CHANNEL_COUNT, 1U, &row)
          == ARRAY_SUCCESS && row == &adc_buffer[1]);

    puts("Selected Channel: 1");

    for (size_t c = 0U; c < SAMPLES_PER_CHANNEL; ++c)
    {
        printf("%u%s", (unsigned)(*row)[c],
               c + 1U == SAMPLES_PER_CHANNEL ? "\n" : " ");
    }

    /* 6. Copy array */
    puts("\n--- Array Copy ---\n");

    CHECK(Array2D_Copy(adc_buffer, copy, CHANNEL_COUNT)
          == ARRAY_SUCCESS);

    CHECK(memcmp(adc_buffer, copy, sizeof(copy)) == 0);

    CHECK(Array2D_Print(copy, CHANNEL_COUNT)
          == ARRAY_SUCCESS);

    /* 7. Additional verification */
    Array2D_Test(adc_buffer);

    CHECK(memcmp(adc_buffer, copy, sizeof(copy)) == 0);

    puts("\nAll API checks: PASSED");

    puts("Multidimensional Array Status: COMPLETED");

    return EXIT_SUCCESS;
}