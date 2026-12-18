/*

Exercise 145: Multi-Channel Sensor Array Processing
Difficulty: Advanced
Concepts: Multidimensional arrays, channel-wise statistics, threshold detection, integer arithmetic and defensive programming.

1. Objective
Develop a C program to process multi-channel ADC measurements and calculate the minimum, maximum, sum, average, peak-to-peak value and threshold violations for each channel.

*/

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <inttypes.h>
#include <stdlib.h>

#define CHANNEL_COUNT       4U
#define SAMPLES_PER_CHANNEL 8U
#define ADC_MAX_VALUE       4095U

/* Sensor operation status codes */
typedef enum
{
    SENSOR_SUCCESS,
    SENSOR_NULL_POINTER,
    SENSOR_INVALID_CHANNEL,
    SENSOR_INVALID_VALUE

} SensorStatus_t;

/* Channel statistics */
typedef struct
{
    uint16_t minimum;
    uint16_t maximum;
    uint32_t sum;
    uint16_t average;
    uint16_t peak_to_peak;
    uint8_t threshold_count;

} ChannelStats_t;

/* Process a single channel */
SensorStatus_t Sensor_ProcessChannel(
    uint16_t (*buffer)[SAMPLES_PER_CHANNEL],
    size_t channel, uint16_t threshold,
    ChannelStats_t *stats)
{
    if (buffer == NULL || stats == NULL)
        return SENSOR_NULL_POINTER;

    if (channel >= CHANNEL_COUNT)
        return SENSOR_INVALID_CHANNEL;

    if (threshold > ADC_MAX_VALUE)
        return SENSOR_INVALID_VALUE;

    ChannelStats_t temp = {0};

    temp.minimum = ADC_MAX_VALUE;

    for (size_t i = 0U; i < SAMPLES_PER_CHANNEL; ++i)
    {
        uint16_t sample = buffer[channel][i];

        if (sample > ADC_MAX_VALUE)
            return SENSOR_INVALID_VALUE;

        /* Minimum calculation */
        if (sample < temp.minimum)
            temp.minimum = sample;

        /* Maximum calculation */
        if (sample > temp.maximum)
            temp.maximum = sample;

        /* Sum calculation */
        temp.sum += sample;

        /* Threshold detection */
        if (sample >= threshold)
            ++temp.threshold_count;
    }

    /* Rounded average */
    temp.average = (uint16_t)((temp.sum +
                   SAMPLES_PER_CHANNEL / 2U) /
                   SAMPLES_PER_CHANNEL);

    /* Peak-to-peak calculation */
    temp.peak_to_peak =
        (uint16_t)(temp.maximum - temp.minimum);

    /* Update output after successful processing */
    *stats = temp;

    return SENSOR_SUCCESS;
}

/* Process all channels */
SensorStatus_t Sensor_ProcessAll(
    uint16_t (*buffer)[SAMPLES_PER_CHANNEL],
    const uint16_t *thresholds,
    ChannelStats_t *results)
{
    if (buffer == NULL || thresholds == NULL || results == NULL)
        return SENSOR_NULL_POINTER;

    ChannelStats_t temp[CHANNEL_COUNT];

    for (size_t c = 0U; c < CHANNEL_COUNT; ++c)
    {
        SensorStatus_t status = Sensor_ProcessChannel(
            buffer, c, thresholds[c], &temp[c]);

        if (status != SENSOR_SUCCESS)
            return status;
    }

    /* Commit results only after all channels succeed */
    for (size_t c = 0U; c < CHANNEL_COUNT; ++c)
        results[c] = temp[c];

    return SENSOR_SUCCESS;
}

/* Generate channel-wise alarm bitmask */
SensorStatus_t Sensor_GetAlarmMask(
    const ChannelStats_t *results,
    uint8_t *alarm_mask)
{
    if (results == NULL || alarm_mask == NULL)
        return SENSOR_NULL_POINTER;

    uint8_t mask = 0U;

    for (size_t c = 0U; c < CHANNEL_COUNT; ++c)
    {
        if (results[c].threshold_count > SAMPLES_PER_CHANNEL)
            return SENSOR_INVALID_VALUE;

        if (results[c].threshold_count > 0U)
            mask |= (uint8_t)(1U << c);
    }

    *alarm_mask = mask;

    return SENSOR_SUCCESS;
}

/* Display channel statistics */
void Sensor_PrintStatistics(const ChannelStats_t *results)
{
    if (results == NULL)
        return;

    puts("CH   Min   Max   Sum     Avg   P-P   Violations");
    puts("------------------------------------------------");

    for (size_t c = 0U; c < CHANNEL_COUNT; ++c)
    {
        const ChannelStats_t *s = &results[c];

        printf("%-5zu%-6u%-6u%-8" PRIu32 "%-6u%-6u%u\n",
               c,
               (unsigned)s->minimum,
               (unsigned)s->maximum,
               s->sum,
               (unsigned)s->average,
               (unsigned)s->peak_to_peak,
               (unsigned)s->threshold_count);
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

/* Compare statistics without comparing structure padding */
static int Stats_Equal(ChannelStats_t a, ChannelStats_t b)
{
    return a.minimum == b.minimum &&
           a.maximum == b.maximum &&
           a.sum == b.sum &&
           a.average == b.average &&
           a.peak_to_peak == b.peak_to_peak &&
           a.threshold_count == b.threshold_count;
}

/* Additional verification tests */
static void Sensor_Test(
    uint16_t (*buffer)[SAMPLES_PER_CHANNEL],
    const uint16_t *thresholds,
    ChannelStats_t *results)
{
    ChannelStats_t saved[CHANNEL_COUNT];

    for (size_t c = 0U; c < CHANNEL_COUNT; ++c)
        saved[c] = results[c];

    ChannelStats_t s = saved[0];

    uint8_t mask = 0xAAU;

    /* Invalid channel tests */
    CHECK(Sensor_ProcessChannel(buffer, 4U, 600U, &s)
          == SENSOR_INVALID_CHANNEL);

    CHECK(Sensor_ProcessChannel(buffer, SIZE_MAX, 600U, &s)
          == SENSOR_INVALID_CHANNEL);

    /* Invalid threshold test */
    CHECK(Sensor_ProcessChannel(buffer, 0U, 5000U, &s)
          == SENSOR_INVALID_VALUE);

    /* NULL pointer tests */
    CHECK(Sensor_ProcessChannel(NULL, 0U, 600U, &s)
          == SENSOR_NULL_POINTER);

    CHECK(Sensor_ProcessChannel(buffer, 0U, 600U, NULL)
          == SENSOR_NULL_POINTER);

    CHECK(Stats_Equal(s, saved[0]));

    /* Invalid sample and partial-update prevention test */
    uint16_t old = buffer[3][7];
    uint16_t first = buffer[0][0];

    buffer[0][0] = 0U;
    buffer[3][7] = 5000U;

    CHECK(Sensor_ProcessChannel(buffer, 3U, 1000U, &s)
          == SENSOR_INVALID_VALUE);

    CHECK(Stats_Equal(s, saved[0]));

    CHECK(Sensor_ProcessAll(buffer, thresholds, results)
          == SENSOR_INVALID_VALUE);

    /* Restore original samples */
    buffer[3][7] = old;
    buffer[0][0] = first;

    /* Invalid threshold array */
    const uint16_t bad_thresholds[CHANNEL_COUNT] = {
        600U, 1800U, 3500U, 5000U
    };

    CHECK(Sensor_ProcessAll(buffer, bad_thresholds, results)
          == SENSOR_INVALID_VALUE);

    CHECK(Sensor_ProcessAll(NULL, thresholds, results)
          == SENSOR_NULL_POINTER);

    CHECK(Sensor_ProcessAll(buffer, NULL, results)
          == SENSOR_NULL_POINTER);

    CHECK(Sensor_ProcessAll(buffer, thresholds, NULL)
          == SENSOR_NULL_POINTER);

    /* Verify complete result preservation */
    for (size_t c = 0U; c < CHANNEL_COUNT; ++c)
        CHECK(Stats_Equal(results[c], saved[c]));

    /* ADC boundary tests */
    uint16_t limits[CHANNEL_COUNT][SAMPLES_PER_CHANNEL] = {0};

    for (size_t i = 0U; i < SAMPLES_PER_CHANNEL; ++i)
        limits[1][i] = ADC_MAX_VALUE;

    /* Minimum ADC value and inclusive threshold */
    CHECK(Sensor_ProcessChannel(limits, 0U, 0U, &s)
          == SENSOR_SUCCESS);

    CHECK(s.minimum == 0U && s.maximum == 0U &&
          s.sum == 0U && s.average == 0U &&
          s.peak_to_peak == 0U && s.threshold_count == 8U);

    /* Maximum ADC value */
    CHECK(Sensor_ProcessChannel(limits, 1U, 4095U, &s)
          == SENSOR_SUCCESS);

    CHECK(s.minimum == 4095U && s.maximum == 4095U &&
          s.sum == 32760U && s.average == 4095U &&
          s.peak_to_peak == 0U && s.threshold_count == 8U);

    /* Average rounding test: 4 / 8 = 0.5 rounds to 1 */
    limits[0][0] = 4U;

    CHECK(Sensor_ProcessChannel(limits, 0U, 4095U, &s)
          == SENSOR_SUCCESS && s.average == 1U);

    /* Alarm mask validation */
    CHECK(Sensor_GetAlarmMask(NULL, &mask)
          == SENSOR_NULL_POINTER);

    CHECK(Sensor_GetAlarmMask(results, NULL)
          == SENSOR_NULL_POINTER);

    saved[3].threshold_count = 9U;

    CHECK(Sensor_GetAlarmMask(saved, &mask)
          == SENSOR_INVALID_VALUE);

    CHECK(mask == 0xAAU);

    Sensor_PrintStatistics(NULL);
}

/* Main application */
int main(void)
{
    uint16_t adc_buffer[CHANNEL_COUNT][SAMPLES_PER_CHANNEL] = {
        {100, 200, 300, 400, 500, 600, 700, 800},
        {1000, 1200, 1400, 1600, 1800, 2000, 2200, 2400},
        {3000, 3200, 3400, 3600, 3800, 4000, 4095, 3500},
        {500, 500, 500, 500, 500, 500, 500, 500}
    };

    const uint16_t thresholds[CHANNEL_COUNT] = {
        600U, 1800U, 3500U, 1000U
    };

    const ChannelStats_t expected[CHANNEL_COUNT] = {
        {100U, 800U, 3600U, 450U, 700U, 3U},
        {1000U, 2400U, 13600U, 1700U, 1400U, 4U},
        {3000U, 4095U, 28595U, 3574U, 1095U, 5U},
        {500U, 500U, 4000U, 500U, 0U, 0U}
    };

    ChannelStats_t results[CHANNEL_COUNT];

    uint8_t alarm_mask = 0U;
    unsigned alarm_count = 0U;

    puts("--- Multi-Channel Sensor Array Processing ---");

    /* 1. Process all channels */
    CHECK(Sensor_ProcessAll(adc_buffer, thresholds, results)
          == SENSOR_SUCCESS);

    /* Verify calculated statistics */
    for (size_t c = 0U; c < CHANNEL_COUNT; ++c)
        CHECK(Stats_Equal(results[c], expected[c]));

    /* 2. Display channel statistics */
    puts("\n--- Channel Statistics ---\n");

    Sensor_PrintStatistics(results);

    /* 3. Generate alarm mask */
    CHECK(Sensor_GetAlarmMask(results, &alarm_mask)
          == SENSOR_SUCCESS && alarm_mask == 0x07U);

    puts("\n--- Threshold Monitoring ---\n");

    for (size_t c = 0U; c < CHANNEL_COUNT; ++c)
    {
        int active = (alarm_mask & (1U << c)) != 0U;

        printf("Channel %zu: %s\n",
               c, active ? "ALARM" : "NORMAL");

        if (active)
            ++alarm_count;
    }

    printf("\nAlarm Mask : 0x%02X\n",
           (unsigned)alarm_mask);

    printf("Alarm Count: %u\n", alarm_count);

    CHECK(alarm_count == 3U);

    /* 4. Additional verification */
    Sensor_Test(adc_buffer, thresholds, results);

    puts("\nAll sensor checks: PASSED");

    puts("Sensor Processing Status: COMPLETED");

    return EXIT_SUCCESS;
}