#include <stdio.h>

#define SENSOR_COUNT        3 

// Function declaration ..
float processTemperature(float rawValue);
float processVoltage(float rawValue);
float processPressure(float rawValue);


int main(void) {
    
    float value;
    // Declare function pointer array..
    float (*sensorFunctions[SENSOR_COUNT])(float);
    int opMode;
    // Prompt data from user..
    printf("Select operation : 1. Temperature, 2. Voltage, 3. Pressure: ");
    if(scanf("%d", &opMode) != 1) {
        printf("Invalid opMode!\n");
        return 1;
    }
    
    if(opMode < 1 || opMode > SENSOR_COUNT) {
        printf("Invalid sensor selection!\n");
        return 3;
    }
    printf("Input the value: ");
    if(scanf("%f", &value) != 1) {
        printf("Invalid input!\n");
        return 2;
    }
    
    opMode -= 1;
    sensorFunctions[0] = &processTemperature;
    sensorFunctions[1] = &processVoltage;
    sensorFunctions[2] = &processPressure;
    
    float result = sensorFunctions[opMode](value);
    
    printf("Result = %0.2f\n", result);
    
    return 0;               // Indicate successful exeuction..
}

// Function definition..
float processTemperature(float rawValue) {
    
    return (rawValue / 10.0f);
}

float processVoltage(float rawValue) {
    return (rawValue * 3.30f);
}

float processPressure(float rawValue) {
    return (rawValue * 0.5f);
}
