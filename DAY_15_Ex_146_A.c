/*
Exercise 146: Capstone — Multi-Channel ADC Data Acquisition and Processing System
Difficulty: Advanced
Concepts: Multidimensional arrays, modular programming, safe indexing, static memory, signal processing and threshold monitoring.


1. Objective
Develop a modular embedded ADC acquisition and processing system that stores measurements from four sensor channels, calculates channel statistics, converts ADC values into millivolts and generates channel-wise alarms.

*/

/*!
File 1: config.h
Central configuration and compile-time safety checks.

*/
#ifndef EX146_CONFIG_H
#define EX146_CONFIG_H

#include <stdint.h>
#include <limits.h>

#define CHANNEL_COUNT       4U
#define SAMPLES_PER_CHANNEL 8U
#define ADC_MAX_VALUE       4095U
#define ADC_REFERENCE_MV    3300U

_Static_assert(CHAR_BIT == 8, "Requires 8-bit bytes");

_Static_assert(CHANNEL_COUNT > 0U && CHANNEL_COUNT <= 8U,
               "Invalid alarm mask capacity");

_Static_assert(SAMPLES_PER_CHANNEL > 0U &&
               SAMPLES_PER_CHANNEL <= UINT8_MAX,
               "Invalid sample count");

_Static_assert(ADC_MAX_VALUE == 4095U,
               "Requires 12-bit ADC");

_Static_assert(ADC_REFERENCE_MV > 0U &&
               ADC_REFERENCE_MV <= UINT16_MAX,
               "Invalid reference voltage");

_Static_assert((uint64_t)ADC_MAX_VALUE * ADC_REFERENCE_MV +
               ADC_MAX_VALUE / 2U <= UINT32_MAX,
               "Voltage conversion overflow");

_Static_assert((uint64_t)ADC_MAX_VALUE * SAMPLES_PER_CHANNEL +
               SAMPLES_PER_CHANNEL / 2U <= UINT32_MAX,
               "Sample accumulation overflow");

#endif

/*! File 2: common.h
Shared data types and status codes. */
#ifndef EX146_COMMON_H
#define EX146_COMMON_H

#include <stdint.h>
#include <stddef.h>

typedef enum
{
    STATUS_SUCCESS,
    STATUS_NULL_POINTER,
    STATUS_INVALID_CHANNEL,
    STATUS_INVALID_SAMPLE,
    STATUS_INVALID_VALUE,
    STATUS_BUFFER_TOO_SMALL,
    STATUS_NOT_READY

} Status_t;

#endif


/*!  File 3: adc.h
Public ADC acquisition interfaces.*/

#ifndef EX146_ADC_H
#define EX146_ADC_H

#include "config.h"
#include "common.h"

void ADC_Init(void);

Status_t ADC_LoadFrame(
    uint16_t (*source)[SAMPLES_PER_CHANNEL]);

Status_t ADC_ReadSample(
    size_t channel,
    size_t sample,
    uint16_t *value);

Status_t ADC_CopyChannel(
    size_t channel,
    uint16_t *destination,
    size_t capacity);

Status_t ADC_ConvertToMillivolts(
    uint16_t raw,
    uint16_t *millivolts);

#endif

/*! File 4: adc.c
Private ADC storage, acquisition, sample access and voltage conversion. */
#include "adc.h"
#include <stdbool.h>
#include <string.h>

/* Private ADC storage */
static uint16_t adc_buffer[CHANNEL_COUNT]
                          [SAMPLES_PER_CHANNEL];

static bool adc_ready = false;

/* Initialize acquisition module */
void ADC_Init(void)
{
    memset(adc_buffer, 0, sizeof(adc_buffer));

    adc_ready = false;
}

/* Acquire a complete ADC frame */
Status_t ADC_LoadFrame(
    uint16_t (*source)[SAMPLES_PER_CHANNEL])
{
    if (source == NULL)
        return STATUS_NULL_POINTER;

    /* Validate the entire frame before committing it */
    for (size_t c = 0U; c < CHANNEL_COUNT; ++c)
        for (size_t s = 0U; s < SAMPLES_PER_CHANNEL; ++s)
            if (source[c][s] > ADC_MAX_VALUE)
                return STATUS_INVALID_VALUE;

    memcpy(adc_buffer, source, sizeof(adc_buffer));

    adc_ready = true;

    return STATUS_SUCCESS;
}

/* Read an individual ADC sample */
Status_t ADC_ReadSample(size_t channel, size_t sample,
                        uint16_t *value)
{
    if (value == NULL)
        return STATUS_NULL_POINTER;

    if (channel >= CHANNEL_COUNT)
        return STATUS_INVALID_CHANNEL;

    if (sample >= SAMPLES_PER_CHANNEL)
        return STATUS_INVALID_SAMPLE;

    if (!adc_ready)
        return STATUS_NOT_READY;

    *value = adc_buffer[channel][sample];

    return STATUS_SUCCESS;
}

/* Copy all samples of a selected channel */
Status_t ADC_CopyChannel(size_t channel,
                         uint16_t *destination,
                         size_t capacity)
{
    if (destination == NULL)
        return STATUS_NULL_POINTER;

    if (channel >= CHANNEL_COUNT)
        return STATUS_INVALID_CHANNEL;

    if (capacity < SAMPLES_PER_CHANNEL)
        return STATUS_BUFFER_TOO_SMALL;

    if (!adc_ready)
        return STATUS_NOT_READY;

    memcpy(destination, adc_buffer[channel],
           sizeof(adc_buffer[channel]));

    return STATUS_SUCCESS;
}

/* Convert ADC measurement to millivolts */
Status_t ADC_ConvertToMillivolts(uint16_t raw,
                                uint16_t *millivolts)
{
    if (millivolts == NULL)
        return STATUS_NULL_POINTER;

    if (raw > ADC_MAX_VALUE)
        return STATUS_INVALID_VALUE;

    *millivolts = (uint16_t)(
        ((uint32_t)raw * ADC_REFERENCE_MV +
         ADC_MAX_VALUE / 2U) / ADC_MAX_VALUE);

    return STATUS_SUCCESS;
}

/*! File 5: processing.h
Channel statistics structure and processing interfaces. */

#ifndef EX146_PROCESSING_H
#define EX146_PROCESSING_H

#include "common.h"
#include "config.h"

typedef struct
{
    uint16_t minimum;
    uint16_t maximum;
    uint32_t sum;
    uint16_t average;
    uint16_t peak_to_peak;
    uint16_t average_mv;
    uint8_t threshold_count;

} ChannelStats_t;

Status_t Processing_Channel(
    size_t channel,
    uint16_t threshold,
    ChannelStats_t *stats);

Status_t Processing_All(
    const uint16_t *thresholds,
    ChannelStats_t *results);

Status_t Processing_GetAlarmMask(
    const ChannelStats_t *results,
    uint8_t *alarm_mask);

void Processing_PrintReport(
    const ChannelStats_t *results);

#endif

/*! File 6: processing.c
Channel-wise statistics, threshold detection and alarm generation. */

#include "processing.h"
#include "adc.h"
#include <stdio.h>
#include <inttypes.h>

/* Process an individual channel */
Status_t Processing_Channel(size_t channel,
                            uint16_t threshold,
                            ChannelStats_t *stats)
{
    if (stats == NULL)
        return STATUS_NULL_POINTER;

    if (channel >= CHANNEL_COUNT)
        return STATUS_INVALID_CHANNEL;

    if (threshold > ADC_MAX_VALUE)
        return STATUS_INVALID_VALUE;

    ChannelStats_t temp = {0};

    temp.minimum = ADC_MAX_VALUE;

    for (size_t i = 0U; i < SAMPLES_PER_CHANNEL; ++i)
    {
        uint16_t sample;

        Status_t status = ADC_ReadSample(channel, i, &sample);

        if (status != STATUS_SUCCESS)
            return status;

        /* Minimum */
        if (sample < temp.minimum)
            temp.minimum = sample;

        /* Maximum */
        if (sample > temp.maximum)
            temp.maximum = sample;

        /* Accumulate samples */
        temp.sum += sample;

        /* Threshold detection */
        if (sample >= threshold)
            ++temp.threshold_count;
    }

    /* Rounded average */
    temp.average = (uint16_t)(
        (temp.sum + SAMPLES_PER_CHANNEL / 2U) /
        SAMPLES_PER_CHANNEL);

    /* Peak-to-peak */
    temp.peak_to_peak =
        (uint16_t)(temp.maximum - temp.minimum);

    /* Average ADC voltage */
    Status_t status =
        ADC_ConvertToMillivolts(temp.average,
                                &temp.average_mv);

    if (status != STATUS_SUCCESS)
        return status;

    /* Commit only after successful processing */
    *stats = temp;

    return STATUS_SUCCESS;
}

/* Process all ADC channels */
Status_t Processing_All(const uint16_t *thresholds,
                        ChannelStats_t *results)
{
    if (thresholds == NULL || results == NULL)
        return STATUS_NULL_POINTER;

    ChannelStats_t temp[CHANNEL_COUNT];

    for (size_t c = 0U; c < CHANNEL_COUNT; ++c)
    {
        Status_t status =
            Processing_Channel(c, thresholds[c], &temp[c]);

        if (status != STATUS_SUCCESS)
            return status;
    }

    /* Prevent partially updated results */
    for (size_t c = 0U; c < CHANNEL_COUNT; ++c)
        results[c] = temp[c];

    return STATUS_SUCCESS;
}

/* Generate channel alarm bitmask */
Status_t Processing_GetAlarmMask(
    const ChannelStats_t *results,
    uint8_t *alarm_mask)
{
    if (results == NULL || alarm_mask == NULL)
        return STATUS_NULL_POINTER;

    uint8_t mask = 0U;

    for (size_t c = 0U; c < CHANNEL_COUNT; ++c)
    {
        if (results[c].threshold_count > SAMPLES_PER_CHANNEL)
            return STATUS_INVALID_VALUE;

        if (results[c].threshold_count > 0U)
            mask |= (uint8_t)(1U << c);
    }

    *alarm_mask = mask;

    return STATUS_SUCCESS;
}

/* Display channel statistics */
void Processing_PrintReport(const ChannelStats_t *results)
{
    if (results == NULL)
        return;

    puts("CH  Min   Max   Sum    Avg   P-P   mV    Count");
    puts("---------------------------------------------");

    for (size_t c = 0U; c < CHANNEL_COUNT; ++c)
    {
        const ChannelStats_t *s = &results[c];

        printf("%-4zu%-6u%-6u%-7" PRIu32
               "%-6u%-6u%-6u%u\n",
               c,
               (unsigned)s->minimum,
               (unsigned)s->maximum,
               s->sum,
               (unsigned)s->average,
               (unsigned)s->peak_to_peak,
               (unsigned)s->average_mv,
               (unsigned)s->threshold_count);
    }
}

/*! File 7: main.c
Application initialization, simulated acquisition, reporting and verification. */

#include "adc.h"
#include "processing.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Always-active verification macro */
#define CHECK(c) do { \
    if (!(c)) { \
        fprintf(stderr, "Test failed at line %d: %s\n", \
                __LINE__, #c); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

/* Simulated ADC measurements */
static uint16_t samples[CHANNEL_COUNT][SAMPLES_PER_CHANNEL] = {
    {100, 200, 300, 400, 500, 600, 700, 800},
    {1000, 1200, 1400, 1600, 1800, 2000, 2200, 2400},
    {3000, 3200, 3400, 3600, 3800, 4000, 4095, 3500},
    {500, 500, 500, 500, 500, 500, 500, 500}
};

/* Channel-specific thresholds */
static const uint16_t thresholds[CHANNEL_COUNT] = {
    600U, 1800U, 3500U, 1000U
};

/* Expected channel statistics */
static const ChannelStats_t expected[CHANNEL_COUNT] = {
    {100, 800, 3600, 450, 700, 363, 3},
    {1000, 2400, 13600, 1700, 1400, 1370, 4},
    {3000, 4095, 28595, 3574, 1095, 2880, 5},
    {500, 500, 4000, 500, 0, 403, 0}
};

/* Compare statistics without comparing structure padding */
static int Stats_Equal(ChannelStats_t a, ChannelStats_t b)
{
    return a.minimum == b.minimum &&
           a.maximum == b.maximum &&
           a.sum == b.sum &&
           a.average == b.average &&
           a.peak_to_peak == b.peak_to_peak &&
           a.average_mv == b.average_mv &&
           a.threshold_count == b.threshold_count;
}

/* Verify acquisition readiness */
static void Test_NotReady(void)
{
    uint16_t value = 999U;
    uint16_t copy[SAMPLES_PER_CHANNEL] = {999U};

    ChannelStats_t s = expected[0];

    CHECK(ADC_ReadSample(0U, 0U, &value)
          == STATUS_NOT_READY);

    CHECK(ADC_CopyChannel(0U, copy, SAMPLES_PER_CHANNEL)
          == STATUS_NOT_READY);

    CHECK(Processing_Channel(0U, 600U, &s)
          == STATUS_NOT_READY);

    CHECK(value == 999U && copy[0] == 999U);

    CHECK(Stats_Equal(s, expected[0]));
}

/* Complete system verification */
static void Test_System(ChannelStats_t *results)
{
    uint16_t value = 999U;

    uint16_t copy[SAMPLES_PER_CHANNEL + 1U] = {0};

    copy[SAMPLES_PER_CHANNEL] = 999U;

    /* Sample read and channel copy tests */
    CHECK(ADC_ReadSample(2U, 6U, &value)
          == STATUS_SUCCESS && value == 4095U);

    CHECK(ADC_CopyChannel(1U, copy,
                          SAMPLES_PER_CHANNEL + 1U)
          == STATUS_SUCCESS);

    CHECK(memcmp(copy, samples[1],
                 sizeof(samples[1])) == 0);

    CHECK(copy[SAMPLES_PER_CHANNEL] == 999U);

    /* Insufficient buffer capacity */
    CHECK(ADC_CopyChannel(0U, copy, 7U)
          == STATUS_BUFFER_TOO_SMALL);

    CHECK(memcmp(copy, samples[1],
                 sizeof(samples[1])) == 0);

    CHECK(copy[SAMPLES_PER_CHANNEL] == 999U);

    /* ADC conversion tests */
    CHECK(ADC_ConvertToMillivolts(0U, &value)
          == STATUS_SUCCESS && value == 0U);

    CHECK(ADC_ConvertToMillivolts(2048U, &value)
          == STATUS_SUCCESS && value == 1650U);

    CHECK(ADC_ConvertToMillivolts(4095U, &value)
          == STATUS_SUCCESS && value == 3300U);

    CHECK(ADC_ConvertToMillivolts(5000U, &value)
          == STATUS_INVALID_VALUE);

    /* Boundary validation */
    CHECK(ADC_ReadSample(SIZE_MAX, 0U, &value)
          == STATUS_INVALID_CHANNEL);

    CHECK(ADC_ReadSample(0U, 8U, &value)
          == STATUS_INVALID_SAMPLE);

    CHECK(value == 3300U);

    /* NULL pointer tests */
    CHECK(ADC_LoadFrame(NULL) == STATUS_NULL_POINTER);

    CHECK(ADC_ReadSample(0U, 0U, NULL)
          == STATUS_NULL_POINTER);

    CHECK(ADC_CopyChannel(0U, NULL, 8U)
          == STATUS_NULL_POINTER);

    CHECK(ADC_ConvertToMillivolts(0U, NULL)
          == STATUS_NULL_POINTER);

    CHECK(Processing_Channel(0U, 0U, NULL)
          == STATUS_NULL_POINTER);

    CHECK(Processing_All(NULL, results)
          == STATUS_NULL_POINTER);

    CHECK(Processing_All(thresholds, NULL)
          == STATUS_NULL_POINTER);

    /* Reject invalid frame without modifying stored data */
    uint16_t invalid[CHANNEL_COUNT][SAMPLES_PER_CHANNEL];

    memcpy(invalid, samples, sizeof(invalid));

    invalid[0][0] = 0U;
    invalid[3][7] = 5000U;

    CHECK(ADC_LoadFrame(invalid)
          == STATUS_INVALID_VALUE);

    for (size_t c = 0U; c < CHANNEL_COUNT; ++c)
    {
        CHECK(ADC_CopyChannel(c, copy, SAMPLES_PER_CHANNEL)
              == STATUS_SUCCESS);

        CHECK(memcmp(copy, samples[c],
                     sizeof(samples[c])) == 0);
    }

    /* Prevent partial statistics updates */
    const uint16_t bad_thresholds[CHANNEL_COUNT] = {
        0U, 1800U, 3500U, 5000U
    };

    CHECK(Processing_All(bad_thresholds, results)
          == STATUS_INVALID_VALUE);

    for (size_t c = 0U; c < CHANNEL_COUNT; ++c)
        CHECK(Stats_Equal(results[c], expected[c]));

    ChannelStats_t s = expected[0];

    CHECK(Processing_Channel(4U, 600U, &s)
          == STATUS_INVALID_CHANNEL);

    CHECK(Processing_Channel(0U, 5000U, &s)
          == STATUS_INVALID_VALUE);

    CHECK(Stats_Equal(s, expected[0]));

    /* Inclusive threshold comparison */
    CHECK(Processing_Channel(0U, 800U, &s)
          == STATUS_SUCCESS &&
          s.threshold_count == 1U);

    /* Alarm mask validation */
    ChannelStats_t bad[CHANNEL_COUNT] = {0};

    uint8_t mask = 0xAAU;

    CHECK(Processing_GetAlarmMask(NULL, &mask)
          == STATUS_NULL_POINTER);

    CHECK(Processing_GetAlarmMask(results, NULL)
          == STATUS_NULL_POINTER);

    bad[3].threshold_count = 9U;

    CHECK(Processing_GetAlarmMask(bad, &mask)
          == STATUS_INVALID_VALUE);

    CHECK(mask == 0xAAU);

    bad[3].threshold_count = 0U;

    CHECK(Processing_GetAlarmMask(bad, &mask)
          == STATUS_SUCCESS && mask == 0U);

    /* Reset invalidates the previous ADC frame */
    ADC_Init();

    Test_NotReady();

    CHECK(ADC_LoadFrame(invalid)
          == STATUS_INVALID_VALUE);

    Test_NotReady();

    CHECK(ADC_LoadFrame(samples)
          == STATUS_SUCCESS);
}

/* Main application */
int main(void)
{
    const char *names[CHANNEL_COUNT] = {
        "Temperature",
        "Voltage",
        "Current",
        "Pressure"
    };

    ChannelStats_t results[CHANNEL_COUNT];

    uint8_t alarm_mask = 0U;
    unsigned alarms = 0U;

    puts("--- Multi-Channel ADC Acquisition and Processing ---\n");

    /* 1. Initialize ADC module */
    ADC_Init();

    Test_NotReady();

    puts("System Initialization : SUCCESS");

    /* 2. Acquire ADC measurements */
    CHECK(ADC_LoadFrame(samples) == STATUS_SUCCESS);

    puts("ADC Frame Acquisition : SUCCESS\n");

    printf("Channels            : %u\n",
           CHANNEL_COUNT);

    printf("Samples per Channel : %u\n",
           SAMPLES_PER_CHANNEL);

    printf("Total Samples       : %u\n",
           CHANNEL_COUNT * SAMPLES_PER_CHANNEL);

    puts("ADC Resolution      : 12 bits");

    printf("Reference Voltage   : %u mV\n",
           ADC_REFERENCE_MV);

    printf("ADC Buffer Memory   : %zu bytes\n",
           sizeof(samples));

    /* 3. Display acquired ADC samples */
    puts("\n--- Acquired ADC Samples ---\n");

    for (size_t c = 0U; c < CHANNEL_COUNT; ++c)
    {
        printf("CH%zu:", c);

        for (size_t i = 0U; i < SAMPLES_PER_CHANNEL; ++i)
        {
            uint16_t value;

            CHECK(ADC_ReadSample(c, i, &value)
                  == STATUS_SUCCESS);

            CHECK(value == samples[c][i]);

            printf(" %u", (unsigned)value);
        }

        putchar('\n');
    }

    /* 4. Process all channels */
    CHECK(Processing_All(thresholds, results)
          == STATUS_SUCCESS);

    for (size_t c = 0U; c < CHANNEL_COUNT; ++c)
        CHECK(Stats_Equal(results[c], expected[c]));

    puts("\n--- Channel Statistics ---\n");

    Processing_PrintReport(results);

    /* 5. Generate alarm mask */
    CHECK(Processing_GetAlarmMask(results, &alarm_mask)
          == STATUS_SUCCESS);

    CHECK(alarm_mask == 0x07U);

    puts("\n--- Channel Alarm Report ---\n");

    for (size_t c = 0U; c < CHANNEL_COUNT; ++c)
    {
        int active = (alarm_mask & (1U << c)) != 0U;

        printf("CH%zu - %-12s: %s\n",
               c, names[c],
               active ? "ALARM" : "NORMAL");

        if (active)
            ++alarms;
    }

    CHECK(alarms == 3U);

    printf("\nAlarm Mask        : 0x%02X\n",
           (unsigned)alarm_mask);

    printf("Active Alarms     : %u\n", alarms);

    printf("Normal Channels   : %u\n",
           CHANNEL_COUNT - alarms);

    /* 6. System verification */
    Test_System(results);

    puts("\nAll API checks: PASSED");

    puts("Capstone Status: COMPLETED");

    return EXIT_SUCCESS;
}


