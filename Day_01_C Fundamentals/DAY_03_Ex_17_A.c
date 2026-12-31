
#include <stdio.h>

#define TEST_CASE_EN        0

#define ADC_MAX_COUNT       4095U
#define ADC_REFERENCE_MV    3300.0f

#define SENSOR_ZERO_VALUE   500.0f          // Sensor's zero mV offset value..
#define MV_PER_DEGREE_C     10.0f           // Sensor sensitivity..

#define MIN_TEMP_C          0.0f
#define MAX_TEMP_C          100.0f

//Function declaration
float adcTomV(unsigned int adc);
float mVToTemp(float mV);
int isTemperatureNormal(float temp);

int main(void) {
    
#if(!TEST_CASE_EN)    

    unsigned int adcCount;
    
    // Prompt data from user..
    printf("Input adcCount: ");
    if(scanf("%u", &adcCount) != 1) {
        
        printf("Invalid input!\n");
        return 1;
    } 
    
    if(adcCount > ADC_MAX_COUNT) {
        
        printf("ADC value out of range!\n");
        return 2;
    }
    
    // Convert adcCount into mV..
    float voltage_mV = adcTomV(adcCount);
    
    // Convert mV to Temperature in celsius..
    float temp_c = mVToTemp(voltage_mV);
    
    // Check the temperature is allowable range..
    if(isTemperatureNormal(temp_c)) {
        printf("Temperature is NORMAL = %0.2fC\n", temp_c);
    } else {
        printf("Temperatue is OUT OF RANGE = %0.2fC\n", temp_c);
    }
    
    printf("ADC value: %u\n", adcCount);
    printf("voltge in milliVolts: %0.2fmV\n", voltage_mV);
    
#else    

    float testTemps[] = {-5.0f, 0.0f, 50.0f, 100.0f, 105.0f};
    int count = sizeof(testTemps) / sizeof(testTemps[0]);
    
    for (int i = 0; i < count; i++)
    {
        printf("%7.2f C -> %s\n",
            testTemps[i],
            isTemperatureNormal(testTemps[i]) ? "NORMAL" : "OUT OF RANGE");
    }
    
#endif

    return 0;   // Indicate successful execution..
}

// Function definition
float adcTomV(unsigned int adc) {
    
    return ((ADC_REFERENCE_MV * adc) / (float)ADC_MAX_COUNT);       // Type conversion for floating-point division..
}

float mVToTemp(float mV) {
    
    return ((mV - SENSOR_ZERO_VALUE) / MV_PER_DEGREE_C);
}

int isTemperatureNormal(float temp) {
    
    return (temp >= MIN_TEMP_C && temp <= MAX_TEMP_C);
}
