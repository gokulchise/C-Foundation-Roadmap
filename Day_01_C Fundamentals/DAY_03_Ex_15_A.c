#include <stdio.h>

#define MAX_MV              3300.0f
#define SENSOR_ZERO_MV      500.0f 
#define MV_PER_DEGREE_C     10.0f 

// Function declaration
float millivoltsToTemperature(float voltage_mV);

int main(void) {
    
    float voltage_mV;
    float temperature;
    // Prompt user to get input..
    printf("Input volatage in mV: ");
    if(scanf("%f", &voltage_mV) != 1) {
        printf("Not valid input!\n");
        return 1;
    }
    
    if(voltage_mV < 0.0f || voltage_mV > MAX_MV) {
        printf("voltage in mV is out-of-range\n");
        return 2;
    }
    
    temperature = millivoltsToTemperature(voltage_mV);
    
    // Display output on the console window..
    printf("Temperature is %0.2fC @ %0.2fmV\n", temperature, voltage_mV);
    
    return 0;                   // Indicate successful execution (or) programe completes successfully..
}

float millivoltsToTemperature(float voltage_mV) {
    
    return ((voltage_mV - SENSOR_ZERO_MV) / MV_PER_DEGREE_C ); 
    
}