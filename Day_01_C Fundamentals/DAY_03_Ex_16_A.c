#include <stdio.h>

#define ADC_MAX_COUNT       4095U 
#define ADC_REFERENCE_MV    3300.0f

#define SENSOR_ZERO_VALUE   500.0f
#define MV_PER_DEGREE_C     10.0f

//Function declaration:
float adcCountTomilliVolts(unsigned int adc);
float mVToTemperature(float mV);

int main(void) {
    
    unsigned int adcCount;
    
    // Prompt user for input data..
    printf("Enter the ADC count: ");
    if(scanf("%u", &adcCount) != 1) {
        printf("Invalid input!\n");
        return 1;
    }
    
    if(adcCount > ADC_MAX_COUNT) {
        printf("ADC value is out of range!\n");
        return 2;
    }
    
    // Convert adcCount to mV:
    float voltage_mV = adcCountTomilliVolts(adcCount);
    
    // Convert mV to temperature:
    float temperature = mVToTemperature(voltage_mV);
    
    // Display values on the console window..
    printf("ADC count: %u\n", adcCount);
    printf("Voltage mV: %0.2f\n", voltage_mV);
    printf("Temperature in C: %0.2f\n", temperature);
    
    return 0;                   // Indicate successful execution..
}


float adcCountTomilliVolts(unsigned int adc) {
    
    return ((ADC_REFERENCE_MV * adc) / (float)ADC_MAX_COUNT);
}

float mVToTemperature(float mV) {
    
    return ((mV - SENSOR_ZERO_VALUE) / (MV_PER_DEGREE_C));
}
