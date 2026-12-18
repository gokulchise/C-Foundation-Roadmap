/*
Exercise 143: Flattened Multidimensional Arrays

Concepts: Array flattening, row-major indexing, linear buffers, pointer arithmetic and multidimensional data reconstruction.


1. Objective
Develop a C program to convert a two-dimensional ADC sample array into a one-dimensional buffer, access measurements using linear indexing and reconstruct the original multidimensional array.


*/

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#define CHANNEL_COUNT       3U
#define SAMPLES_PER_CHANNEL 4U
#define ADC_MAX_VALUE       4095U

#define BUFFER_SIZE \
    (CHANNEL_COUNT * SAMPLES_PER_CHANNEL)

/* Array operation status codes */
typedef enum
{
    ARRAY_SUCCESS,
    ARRAY_NULL_POINTER,
    ARRAY_INVALID_SIZE,
    ARRAY_INVALID_CHANNEL,
    ARRAY_INVALID_SAMPLE,
    ARRAY_INVALID_VALUE,
    ARRAY_BUFFER_TOO_SMALL

} ArrayStatus_t;

/* Convert row and column into a linear index */
ArrayStatus_t Array_GetLinearIndex(size_t channel,
                                  size_t sample,
                                  size_t *index)
{
    if (index == NULL)
        return ARRAY_NULL_POINTER;

    if (channel >= CHANNEL_COUNT)
        return ARRAY_INVALID_CHANNEL;

    if (sample >= SAMPLES_PER_CHANNEL)
        return ARRAY_INVALID_SAMPLE;

    *index = channel * SAMPLES_PER_CHANNEL + sample;

    return ARRAY_SUCCESS;
}

/* Validate a complete linear buffer */
static ArrayStatus_t Array_ValidateFlat(
    const uint16_t *buffer, size_t size)
{
    if (buffer == NULL)
        return ARRAY_NULL_POINTER;

    if (size != BUFFER_SIZE)
        return ARRAY_INVALID_SIZE;

    for (size_t i = 0U; i < size; ++i)
        if (buffer[i] > ADC_MAX_VALUE)
            return ARRAY_INVALID_VALUE;

    return ARRAY_SUCCESS;
}

/* Convert 2D array into 1D array */
ArrayStatus_t Array_Flatten(
    uint16_t (*source)[SAMPLES_PER_CHANNEL],
    uint16_t *destination, size_t capacity)
{
    if (source == NULL || destination == NULL)
        return ARRAY_NULL_POINTER;

    if (capacity < BUFFER_SIZE)
        return ARRAY_BUFFER_TOO_SMALL;

    /* Validate all source values before writing */
    for (size_t r = 0U; r < CHANNEL_COUNT; ++r)
        for (size_t c = 0U; c < SAMPLES_PER_CHANNEL; ++c)
            if (source[r][c] > ADC_MAX_VALUE)
                return ARRAY_INVALID_VALUE;

    /* Flatten in row-major order */
    for (size_t r = 0U; r < CHANNEL_COUNT; ++r)
        for (size_t c = 0U; c < SAMPLES_PER_CHANNEL; ++c)
            destination[r * SAMPLES_PER_CHANNEL + c] =
                source[r][c];

    return ARRAY_SUCCESS;
}

/* Reconstruct 2D array from 1D array */
ArrayStatus_t Array_Unflatten(
    const uint16_t *source, size_t size,
    uint16_t (*destination)[SAMPLES_PER_CHANNEL])
{
    if (destination == NULL)
        return ARRAY_NULL_POINTER;

    ArrayStatus_t status = Array_ValidateFlat(source, size);

    if (status != ARRAY_SUCCESS)
        return status;

    for (size_t i = 0U; i < size; ++i)
        destination[i / SAMPLES_PER_CHANNEL]
                   [i % SAMPLES_PER_CHANNEL] = source[i];

    return ARRAY_SUCCESS;
}

/* Read a flattened array element */
ArrayStatus_t Array_FlatRead(
    const uint16_t *buffer, size_t size,
    size_t channel, size_t sample,
    uint16_t *value)
{
    if (buffer == NULL || value == NULL)
        return ARRAY_NULL_POINTER;

    if (size != BUFFER_SIZE)
        return ARRAY_INVALID_SIZE;

    size_t index;

    ArrayStatus_t status =
        Array_GetLinearIndex(channel, sample, &index);

    if (status != ARRAY_SUCCESS)
        return status;

    if (buffer[index] > ADC_MAX_VALUE)
        return ARRAY_INVALID_VALUE;

    *value = buffer[index];

    return ARRAY_SUCCESS;
}

/* Write a flattened array element */
ArrayStatus_t Array_FlatWrite(
    uint16_t *buffer, size_t size,
    size_t channel, size_t sample,
    uint16_t value)
{
    if (buffer == NULL)
        return ARRAY_NULL_POINTER;

    if (size != BUFFER_SIZE)
        return ARRAY_INVALID_SIZE;

    size_t index;

    ArrayStatus_t status =
        Array_GetLinearIndex(channel, sample, &index);

    if (status != ARRAY_SUCCESS)
        return status;

    if (value > ADC_MAX_VALUE)
        return ARRAY_INVALID_VALUE;

    buffer[index] = value;

    return ARRAY_SUCCESS;
}

/* Display flattened array */
ArrayStatus_t Array_PrintFlat(
    const uint16_t *buffer, size_t size)
{
    ArrayStatus_t status = Array_ValidateFlat(buffer, size);

    if (status != ARRAY_SUCCESS)
        return status;

    for (size_t i = 0U; i < size; ++i)
    {
        printf("%u%s", (unsigned)buffer[i],
               i + 1U == size ? "\n" : " ");
    }

    return ARRAY_SUCCESS;
}

/* Display two-dimensional array */
static void Array_Print2D(
    uint16_t (*buffer)[SAMPLES_PER_CHANNEL])
{
    for (size_t r = 0U; r < CHANNEL_COUNT; ++r)
    {
        printf("Channel %zu:", r);

        for (size_t c = 0U; c < SAMPLES_PER_CHANNEL; ++c)
            printf(" %u", (unsigned)buffer[r][c]);

        putchar('\n');
    }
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
static void Array_Test(void)
{
    uint16_t source[CHANNEL_COUNT][SAMPLES_PER_CHANNEL] = {0};
    uint16_t dest[CHANNEL_COUNT][SAMPLES_PER_CHANNEL] = {{1U}};

    uint16_t flat[BUFFER_SIZE + 1U] = {0};

    flat[BUFFER_SIZE] = 999U;

    size_t index = 99U;
    uint16_t value = 999U;

    /* Verify every linear index */
    for (size_t r = 0U; r < CHANNEL_COUNT; ++r)
    {
        for (size_t c = 0U; c < SAMPLES_PER_CHANNEL; ++c)
        {
            CHECK(Array_GetLinearIndex(r, c, &index)
                  == ARRAY_SUCCESS);

            CHECK(index == r * SAMPLES_PER_CHANNEL + c);

            source[r][c] = (uint16_t)index;
        }
    }

    /* Test ADC boundary and destination capacity */
    source[2][3] = ADC_MAX_VALUE;

    CHECK(Array_Flatten(source, flat, BUFFER_SIZE + 1U)
          == ARRAY_SUCCESS);

    CHECK(flat[BUFFER_SIZE] == 999U &&
          flat[11] == ADC_MAX_VALUE);

    CHECK(Array_Unflatten(flat, BUFFER_SIZE, dest)
          == ARRAY_SUCCESS);

    CHECK(memcmp(source, dest, sizeof(dest)) == 0);

    /* Preserve destination before failure tests */
    uint16_t saved[BUFFER_SIZE + 1U];

    memcpy(saved, flat, sizeof(flat));

    source[2][3] = 5000U;

    /* Flattening failure tests */
    CHECK(Array_Flatten(source, flat, BUFFER_SIZE)
          == ARRAY_INVALID_VALUE);

    CHECK(Array_Flatten(source, flat, BUFFER_SIZE - 1U)
          == ARRAY_BUFFER_TOO_SMALL);

    CHECK(Array_Flatten(NULL, flat, BUFFER_SIZE)
          == ARRAY_NULL_POINTER);

    CHECK(Array_Flatten(source, NULL, BUFFER_SIZE)
          == ARRAY_NULL_POINTER);

    CHECK(memcmp(saved, flat, sizeof(flat)) == 0);

    /* Invalid write tests */
    CHECK(Array_FlatWrite(flat, BUFFER_SIZE, 0U, 0U, 5000U)
          == ARRAY_INVALID_VALUE);

    CHECK(Array_FlatWrite(flat, BUFFER_SIZE, SIZE_MAX, 0U, 1U)
          == ARRAY_INVALID_CHANNEL);

    CHECK(Array_FlatWrite(flat, BUFFER_SIZE, 0U, 4U, 1U)
          == ARRAY_INVALID_SAMPLE);

    CHECK(Array_FlatWrite(flat, 0U, 0U, 0U, 1U)
          == ARRAY_INVALID_SIZE);

    CHECK(Array_FlatWrite(NULL, BUFFER_SIZE, 0U, 0U, 1U)
          == ARRAY_NULL_POINTER);

    CHECK(memcmp(saved, flat, sizeof(flat)) == 0);

    /* Linear index validation */
    index = 99U;

    CHECK(Array_GetLinearIndex(3U, 0U, &index)
          == ARRAY_INVALID_CHANNEL);

    CHECK(Array_GetLinearIndex(0U, SIZE_MAX, &index)
          == ARRAY_INVALID_SAMPLE);

    CHECK(Array_GetLinearIndex(0U, 0U, NULL)
          == ARRAY_NULL_POINTER);

    CHECK(index == 99U);

    /* Invalid read tests */
    CHECK(Array_FlatRead(flat, BUFFER_SIZE, 3U, 0U, &value)
          == ARRAY_INVALID_CHANNEL);

    CHECK(Array_FlatRead(flat, BUFFER_SIZE, 0U, 4U, &value)
          == ARRAY_INVALID_SAMPLE);

    CHECK(Array_FlatRead(flat, 13U, 0U, 0U, &value)
          == ARRAY_INVALID_SIZE);

    CHECK(Array_FlatRead(NULL, BUFFER_SIZE, 0U, 0U, &value)
          == ARRAY_NULL_POINTER);

    CHECK(Array_FlatRead(flat, BUFFER_SIZE, 0U, 0U, NULL)
          == ARRAY_NULL_POINTER);

    flat[11] = 5000U;

    CHECK(Array_FlatRead(flat, BUFFER_SIZE, 2U, 3U, &value)
          == ARRAY_INVALID_VALUE);

    CHECK(value == 999U);

    /* Reconstruction failure tests */
    CHECK(Array_Unflatten(flat, BUFFER_SIZE, dest)
          == ARRAY_INVALID_VALUE);

    CHECK(Array_Unflatten(flat, 13U, dest)
          == ARRAY_INVALID_SIZE);

    CHECK(Array_Unflatten(NULL, BUFFER_SIZE, dest)
          == ARRAY_NULL_POINTER);

    CHECK(Array_Unflatten(flat, BUFFER_SIZE, NULL)
          == ARRAY_NULL_POINTER);

    CHECK(memcmp(dest, saved, sizeof(dest)) == 0);

    /* Print validation tests */
    CHECK(Array_PrintFlat(flat, BUFFER_SIZE)
          == ARRAY_INVALID_VALUE);

    CHECK(Array_PrintFlat(NULL, BUFFER_SIZE)
          == ARRAY_NULL_POINTER);

    CHECK(Array_PrintFlat(flat, 0U)
          == ARRAY_INVALID_SIZE);
}

/* Main application */
int main(void)
{
    uint16_t adc_buffer[CHANNEL_COUNT][SAMPLES_PER_CHANNEL] = {
        {100U, 200U, 300U, 400U},
        {500U, 600U, 700U, 800U},
        {900U, 1000U, 1100U, 1200U}
    };

    uint16_t flat[BUFFER_SIZE] = {0};

    uint16_t reconstructed[CHANNEL_COUNT]
                          [SAMPLES_PER_CHANNEL] = {0};

    size_t index = 0U;
    uint16_t value = 0U;

    puts("--- Flattened Multidimensional Arrays ---\n");

    /* 1. Original buffer */
    puts("Original 2D ADC Buffer:");

    Array_Print2D(adc_buffer);

    /* 2. Flatten array */
    puts("\n--- Flattened Buffer ---\n");

    CHECK(Array_Flatten(adc_buffer, flat, BUFFER_SIZE)
          == ARRAY_SUCCESS);

    CHECK(Array_PrintFlat(flat, BUFFER_SIZE)
          == ARRAY_SUCCESS);

    for (size_t i = 0U; i < BUFFER_SIZE; ++i)
        CHECK(flat[i] == 100U * (i + 1U));

    /* 3. Linear index calculation */
    puts("\n--- Linear Index Calculation ---\n");

    const size_t samples[] = {2U, 3U, 1U};

    for (size_t r = 0U; r < CHANNEL_COUNT; ++r)
    {
        CHECK(Array_GetLinearIndex(r, samples[r], &index)
              == ARRAY_SUCCESS);

        printf("Channel %zu, Sample %zu: Index %zu\n",
               r, samples[r], index);
    }

    /* 4. Flattened array read */
    puts("\n--- Flattened Array Read ---\n");

    CHECK(Array_FlatRead(flat, BUFFER_SIZE, 1U, 2U, &value)
          == ARRAY_SUCCESS);

    CHECK(value == 700U);

    printf("Channel 1, Sample 2: %u\n", (unsigned)value);

    CHECK(Array_FlatRead(flat, BUFFER_SIZE, 2U, 3U, &value)
          == ARRAY_SUCCESS);

    CHECK(value == 1200U);

    printf("Channel 2, Sample 3: %u\n", (unsigned)value);

    CHECK(Array_FlatRead(flat, BUFFER_SIZE, 3U, 0U, &value)
          == ARRAY_INVALID_CHANNEL);

    puts("Channel 3, Sample 0: INVALID_CHANNEL");

    /* 5. Flattened array write */
    puts("\n--- Flattened Array Write ---\n");

    CHECK(Array_FlatWrite(flat, BUFFER_SIZE, 1U, 2U, 2048U)
          == ARRAY_SUCCESS);

    puts("Write 2048 at [1][2]: SUCCESS");

    CHECK(Array_FlatWrite(flat, BUFFER_SIZE, 0U, 1U, 5000U)
          == ARRAY_INVALID_VALUE);

    puts("Write 5000 at [0][1]: INVALID_VALUE");

    CHECK(flat[6] == 2048U && flat[1] == 200U);

    puts("\nUpdated Flat Buffer:");

    CHECK(Array_PrintFlat(flat, BUFFER_SIZE)
          == ARRAY_SUCCESS);

    /* 6. Reconstruct 2D array */
    puts("\n--- Reconstructed 2D Buffer ---\n");

    CHECK(Array_Unflatten(flat, BUFFER_SIZE, reconstructed)
          == ARRAY_SUCCESS);

    CHECK(reconstructed[1][2] == 2048U &&
          adc_buffer[1][2] == 700U);

    Array_Print2D(reconstructed);

    /* 7. Verification */
    Array_Test();

    puts("\nAll API checks: PASSED");

    puts("Flattened Array Status: COMPLETED");

    return EXIT_SUCCESS;
}