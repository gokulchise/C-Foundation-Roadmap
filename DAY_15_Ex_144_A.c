/*
Exercise 144: Lookup Tables and Multidimensional Interpolation
Difficulty: Advanced
Concepts: Two-dimensional lookup tables (LUT), bilinear interpolation, fixed-point arithmetic, calibration and boundary validation.


1. Objective
Develop a two-dimensional sensor calibration lookup table that calculates a compensated voltage based on temperature and ADC input using bilinear interpolation without floating-point arithmetic.

*/

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>

#define TEMP_POINTS 3U
#define ADC_POINTS  3U

/* Temperature calibration points */
static const int16_t temperature_axis[TEMP_POINTS] = {
    0, 25, 50
};

/* ADC calibration points */
static const uint16_t adc_axis[ADC_POINTS] = {
    0U, 2000U, 4000U
};

/* Calibrated voltage in millivolts */
static const uint16_t calibration_table[TEMP_POINTS][ADC_POINTS] = {
    {0U, 1600U, 3200U},
    {0U, 1650U, 3300U},
    {0U, 1700U, 3400U}
};

/* LUT operation status codes */
typedef enum
{
    LUT_SUCCESS,
    LUT_NULL_POINTER,
    LUT_OUT_OF_RANGE

} LUTStatus_t;

/* Find temperature interval */
LUTStatus_t LUT_FindTemperatureInterval(
    int16_t temperature, size_t *index)
{
    if (index == NULL)
        return LUT_NULL_POINTER;

    if (temperature < temperature_axis[0] ||
        temperature > temperature_axis[TEMP_POINTS - 1U])
        return LUT_OUT_OF_RANGE;

    for (size_t i = 0U; i < TEMP_POINTS - 1U; ++i)
    {
        if (temperature <= temperature_axis[i + 1U])
        {
            *index = i;

            return LUT_SUCCESS;
        }
    }

    return LUT_OUT_OF_RANGE;
}

/* Find ADC interval */
LUTStatus_t LUT_FindADCInterval(
    uint16_t adc, size_t *index)
{
    if (index == NULL)
        return LUT_NULL_POINTER;

    if (adc < adc_axis[0] ||
        adc > adc_axis[ADC_POINTS - 1U])
        return LUT_OUT_OF_RANGE;

    for (size_t i = 0U; i < ADC_POINTS - 1U; ++i)
    {
        if (adc <= adc_axis[i + 1U])
        {
            *index = i;

            return LUT_SUCCESS;
        }
    }

    return LUT_OUT_OF_RANGE;
}

/* Perform integer-based bilinear interpolation */
LUTStatus_t LUT_Interpolate(
    int16_t temperature,
    uint16_t adc,
    uint16_t *millivolts)
{
    if (millivolts == NULL)
        return LUT_NULL_POINTER;

    size_t r, c;

    /* Find temperature interval */
    LUTStatus_t status =
        LUT_FindTemperatureInterval(temperature, &r);

    if (status != LUT_SUCCESS)
        return status;

    /* Find ADC interval */
    status = LUT_FindADCInterval(adc, &c);

    if (status != LUT_SUCCESS)
        return status;

    /* Calculate interval width and height */
    uint64_t w =
        (uint64_t)(adc_axis[c + 1U] - adc_axis[c]);

    uint64_t h =
        (uint64_t)((int32_t)temperature_axis[r + 1U] -
                            temperature_axis[r]);

    /* Calculate interpolation distances */
    uint64_t x =
        (uint64_t)(adc - adc_axis[c]);

    uint64_t y =
        (uint64_t)((int32_t)temperature -
                            temperature_axis[r]);

    /* Retrieve four neighboring calibration values */
    uint64_t q00 = calibration_table[r][c];
    uint64_t q01 = calibration_table[r][c + 1U];
    uint64_t q10 = calibration_table[r + 1U][c];
    uint64_t q11 = calibration_table[r + 1U][c + 1U];

    /* Bilinear interpolation */
    uint64_t numerator =
          q00 * (w - x) * (h - y)
        + q01 * x       * (h - y)
        + q10 * (w - x) * y
        + q11 * x       * y;

    uint64_t denominator = w * h;

    /* Round once, after both interpolation dimensions */
    *millivolts =
        (uint16_t)((numerator + denominator / 2U) /
                    denominator);

    return LUT_SUCCESS;
}

/* Display calibration lookup table */
void LUT_PrintTable(void)
{
    printf("%-10s", "Temp (C)");

    for (size_t c = 0U; c < ADC_POINTS; ++c)
        printf("ADC %-7u", (unsigned)adc_axis[c]);

    putchar('\n');

    for (size_t r = 0U; r < TEMP_POINTS; ++r)
    {
        printf("%-10d", (int)temperature_axis[r]);

        for (size_t c = 0U; c < ADC_POINTS; ++c)
        {
            printf("%-11u",
                   (unsigned)calibration_table[r][c]);
        }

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
static void LUT_Test(void)
{
    size_t index = 99U;
    uint16_t mv = 999U;

    /* Verify all nine exact calibration points */
    for (size_t r = 0U; r < TEMP_POINTS; ++r)
    {
        for (size_t c = 0U; c < ADC_POINTS; ++c)
        {
            CHECK(LUT_Interpolate(temperature_axis[r],
                                  adc_axis[c], &mv)
                  == LUT_SUCCESS &&
                  mv == calibration_table[r][c]);
        }
    }

    /* Interval selection tests */
    CHECK(LUT_FindTemperatureInterval(25, &index)
          == LUT_SUCCESS && index == 0U);

    CHECK(LUT_FindTemperatureInterval(50, &index)
          == LUT_SUCCESS && index == 1U);

    CHECK(LUT_FindADCInterval(4000U, &index)
          == LUT_SUCCESS && index == 1U);

    /* Integer rounding tests */
    CHECK(LUT_Interpolate(25, 1001U, &mv)
          == LUT_SUCCESS && mv == 826U);

    CHECK(LUT_Interpolate(25, 20U, &mv)
          == LUT_SUCCESS && mv == 17U);

    CHECK(LUT_Interpolate(25, 1003U, &mv)
          == LUT_SUCCESS && mv == 827U);

    mv = 999U;
    index = 99U;

    /* Out-of-range tests */
    CHECK(LUT_Interpolate(-5, 2000U, &mv)
          == LUT_OUT_OF_RANGE);

    CHECK(LUT_Interpolate(60, 2000U, &mv)
          == LUT_OUT_OF_RANGE);

    CHECK(LUT_Interpolate(25, 4095U, &mv)
          == LUT_OUT_OF_RANGE);

    CHECK(LUT_FindTemperatureInterval(-1, &index)
          == LUT_OUT_OF_RANGE);

    CHECK(LUT_FindADCInterval(4001U, &index)
          == LUT_OUT_OF_RANGE);

    /* NULL pointer tests */
    CHECK(LUT_Interpolate(25, 2000U, NULL)
          == LUT_NULL_POINTER);

    CHECK(LUT_FindTemperatureInterval(0, NULL)
          == LUT_NULL_POINTER);

    CHECK(LUT_FindADCInterval(0U, NULL)
          == LUT_NULL_POINTER);

    /* Verify output preservation */
    CHECK(mv == 999U && index == 99U);
}

/* Main application */
int main(void)
{
    const struct
    {
        int16_t temperature;
        uint16_t adc;
        uint16_t expected;
        LUTStatus_t status;

    } tests[] = {
        {0,  2000U, 1600U, LUT_SUCCESS},
        {25, 2000U, 1650U, LUT_SUCCESS},
        {50, 4000U, 3400U, LUT_SUCCESS},
        {10, 1000U, 810U,  LUT_SUCCESS},
        {20, 3000U, 2460U, LUT_SUCCESS},
        {40, 3500U, 2940U, LUT_SUCCESS},
        {25, 1000U, 825U,  LUT_SUCCESS},
        {50, 0U,    0U,    LUT_SUCCESS},
        {60, 2000U, 0U,    LUT_OUT_OF_RANGE},
        {25, 4500U, 0U,    LUT_OUT_OF_RANGE}
    };

    puts("--- Lookup Tables and Multidimensional Interpolation ---");

    /* 1. Display calibration table */
    puts("\n--- Sensor Calibration Table ---\n");

    LUT_PrintTable();

    /* 2. Bilinear interpolation */
    puts("\n--- Bilinear Interpolation ---\n");

    puts("Temperature   ADC Input   Voltage");

    for (size_t i = 0U;
         i < sizeof(tests) / sizeof(tests[0]); ++i)
    {
        uint16_t mv = 999U;

        LUTStatus_t status =
            LUT_Interpolate(tests[i].temperature,
                            tests[i].adc, &mv);

        CHECK(status == tests[i].status);

        printf("%-3d C         %-12u",
               (int)tests[i].temperature,
               (unsigned)tests[i].adc);

        if (status == LUT_SUCCESS)
        {
            CHECK(mv == tests[i].expected);

            printf("%u mV\n", (unsigned)mv);
        }
        else
        {
            CHECK(mv == 999U);

            puts("OUT_OF_RANGE");
        }
    }

    /* 3. Additional verification */
    LUT_Test();

    puts("\nAll LUT checks: PASSED");

    puts("LUT Interpolation Status: COMPLETED");

    return EXIT_SUCCESS;
}