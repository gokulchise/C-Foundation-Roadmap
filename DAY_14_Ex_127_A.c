#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <inttypes.h>
#include <assert.h>

/* ADC configuration macros */
#define ADC_RESOLUTION_BITS  12U
#define ADC_MAX_VALUE        ((1UL << ADC_RESOLUTION_BITS) - 1UL)
#define ADC_REFERENCE_MV     3300U
#define ADC_SAMPLE_COUNT     6U
#define VOLTAGE_THRESHOLD_MV 2500U

/* ADC status codes */
typedef enum
{
    ADC_SUCCESS,
    ADC_INVALID_INPUT,
    ADC_NULL_POINTER

} ADC_Status_t;

/* Display ADC configuration */
void ADC_PrintConfiguration(void)
{
    puts("--- ADC Configuration ---\n");

    printf("ADC Resolution    : %u bits\n",
           ADC_RESOLUTION_BITS);

    printf("ADC Maximum Value : %lu\n",
           ADC_MAX_VALUE);

    printf("Reference Voltage : %u mV\n",
           ADC_REFERENCE_MV);

    printf("Voltage Threshold : %u mV\n",
           VOLTAGE_THRESHOLD_MV);

    printf("Sample Count      : %u\n",
           ADC_SAMPLE_COUNT);
}

/* Convert raw ADC value to millivolts */
ADC_Status_t ADC_ConvertToMillivolts(
    uint16_t raw, uint32_t *millivolts)
{
    /* NULL pointer validation */
    if (millivolts == NULL)
        return ADC_NULL_POINTER;

    /* Input range validation */
    if (raw > ADC_MAX_VALUE)
        return ADC_INVALID_INPUT;

    const uint32_t max = (uint32_t)ADC_MAX_VALUE;

    /* Integer conversion with rounding */
    *millivolts = ((uint32_t)raw * ADC_REFERENCE_MV +
                   max / 2U) / max;

    return ADC_SUCCESS;
}

/* Check voltage threshold */
bool ADC_IsThresholdReached(uint32_t millivolts)
{
    return millivolts >= VOLTAGE_THRESHOLD_MV;
}

/* Main function */
int main(void)
{
    const uint16_t samples[ADC_SAMPLE_COUNT] = {
        0U, 1024U, 2048U, 3072U, 4095U, 5000U
    };

    uint32_t mv = 0U;
    ADC_Status_t status;

    puts("--- Object-Like Macros and Expansion ---\n");

    /* 1. Display configuration */
    ADC_PrintConfiguration();

    /* 2. ADC conversion */
    puts("\n--- ADC Conversion ---\n");

    puts("Raw ADC    Voltage (mV)  Status");

    for (size_t i = 0U; i < ADC_SAMPLE_COUNT; ++i)
    {
        status = ADC_ConvertToMillivolts(samples[i], &mv);

        printf("%-11u", (unsigned)samples[i]);

        if (status == ADC_SUCCESS)
        {
            printf("%-14" PRIu32 "%s\n", mv,
                   ADC_IsThresholdReached(mv) ?
                   "HIGH" : "NORMAL");
        }
        else
        {
            printf("%-14s%s\n", "--", "INVALID_INPUT");
        }
    }

    /* 3. Verification */
    puts("\n--- Verification ---\n");

    /* Zero input test */
    assert(ADC_ConvertToMillivolts(0U, &mv)
           == ADC_SUCCESS && mv == 0U);

    puts("Zero Input Test          : PASSED");

    /* Maximum input test */
    assert(ADC_ConvertToMillivolts(4095U, &mv)
           == ADC_SUCCESS && mv == 3300U);

    puts("Maximum Input Test       : PASSED");

    /* Rounding test */
    assert(ADC_ConvertToMillivolts(1024U, &mv)
           == ADC_SUCCESS && mv == 825U);

    assert(ADC_ConvertToMillivolts(2048U, &mv)
           == ADC_SUCCESS && mv == 1650U);

    assert(ADC_ConvertToMillivolts(3072U, &mv)
           == ADC_SUCCESS && mv == 2476U);

    puts("Rounding Test            : PASSED");

    /* Invalid input test */
    mv = 1234U;

    assert(ADC_ConvertToMillivolts(4096U, &mv)
           == ADC_INVALID_INPUT && mv == 1234U);

    assert(ADC_ConvertToMillivolts(UINT16_MAX, &mv)
           == ADC_INVALID_INPUT && mv == 1234U);

    puts("Invalid Input Test       : PASSED");

    /* NULL pointer test */
    assert(ADC_ConvertToMillivolts(1024U, NULL)
           == ADC_NULL_POINTER);

    puts("NULL Pointer Test        : PASSED");

    /* Threshold boundary test */
    assert(!ADC_IsThresholdReached(2499U));

    assert(ADC_IsThresholdReached(2500U));

    assert(ADC_IsThresholdReached(2501U));

    puts("Threshold Boundary Test  : PASSED");

    /* Output preservation test */
    assert(ADC_ConvertToMillivolts(5000U, &mv)
           == ADC_INVALID_INPUT && mv == 1234U);

    puts("Output Preservation Test : PASSED");

    puts("\nMacro Expansion Status: COMPLETED");

    return 0;
}