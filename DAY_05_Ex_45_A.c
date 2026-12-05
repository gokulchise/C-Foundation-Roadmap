#include <stdio.h>
#include <stdint.h>

#define ADC_RESOLUTION    (12U)
#define ADC_MAX_VALUE     (4095U)
#define ADC_REF_MV        (3300U)
#define ADC_MASK          (0x0FFFU)

/* Extract the 12-bit ADC value */
uint16_t ExtractADCValue(uint16_t adc_register)
{
    return (uint16_t)(adc_register & ADC_MASK);
}

/* Validate ADC value */
uint8_t IsValidADCValue(uint16_t adc_value)
{
    return (adc_value <= ADC_MAX_VALUE) ? 1U : 0U;
}

/* Convert ADC value into millivolts */
uint16_t ADCToMillivolts(uint16_t adc_value)
{
    return (uint16_t)(((uint32_t)adc_value * ADC_REF_MV) /
                       ADC_MAX_VALUE);
}

/* Convert ADC value into integer percentage */
uint8_t ADCToPercentage(uint16_t adc_value)
{
    return (uint8_t)(((uint32_t)adc_value * 100U) /
                     ADC_MAX_VALUE);
}

/* Calculate percentage with two decimal places */
uint16_t ADCToPercentageX100(uint16_t adc_value)
{
    return (uint16_t)(((uint32_t)adc_value * 10000U) /
                      ADC_MAX_VALUE);
}

/* Main function */
int main(void)
{
    uint16_t adc_register = 0xA800U;

    uint16_t adc_value;
    uint16_t voltage_mv;
    uint8_t percentage;
    uint16_t precise_percentage;

    /* Extract ADC value */
    adc_value = ExtractADCValue(adc_register);

    printf("ADC Register        : 0x%04X\n",
           (unsigned int)adc_register);

    printf("Extracted ADC Value : %u\n",
           (unsigned int)adc_value);

    /* Validate ADC value before conversion */
    if (IsValidADCValue(adc_value) == 0U)
    {
        printf("ADC Value Valid     : NO\n");
        return 1;
    }

    printf("ADC Value Valid     : YES\n");

    /* Perform ADC conversions */
    voltage_mv = ADCToMillivolts(adc_value);

    percentage = ADCToPercentage(adc_value);

    precise_percentage = ADCToPercentageX100(adc_value);

    /* Display results */
    printf("\nVoltage             : %u mV\n",
           (unsigned int)voltage_mv);

    printf("Percentage          : %u%%\n",
           (unsigned int)percentage);

    printf("Precise Percentage  : %u.%02u%%\n",
           (unsigned int)(precise_percentage / 100U),
           (unsigned int)(precise_percentage % 100U));

    return 0;
}


