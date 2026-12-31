
#include <stdio.h>

#define ADC_MAX_COUNT           4095U
#define ADC_REFERENCE_MV        3300.0f 

// Function declaration..
float adcToMillivolts(unsigned int adcCount);

int main(void) {
    
    unsigned int adcValue;
    
    // Prompt user to input adcValue:
    printf("Input ADC Value: ");
    if(scanf("%u", &adcValue) != 1) {
        printf("Invalid ADC value!\n");
        return -1;
    }
    
    if (adcValue > ADC_MAX_COUNT)
    {
        printf("ADC value out of range!\n");
        return 1;
    }
    
    float mv_value = adcToMillivolts(adcValue);
    
    // Display output value on the console window..
    printf("mV value : %0.2fmV of ADC count: %u\n", mv_value, adcValue);
    
    return 0;                       // Indicate successful execution (or) programe completes successfully..
}

// Function definition
float adcToMillivolts(unsigned int adcCount) {

    return ((ADC_REFERENCE_MV * adcCount) / (float)ADC_MAX_COUNT);
}
