#include <stdio.h>

// Function declration..
int initializeSensor(void);
float readSensor(void);

// structure declration..
typedef struct {
    
    const char *name;                   // Sensor identification.
    int (*init) (void);                 // pointer to an initialization function.
    float (*read) (void);               // pointer to a data-reading function.
    
} SensorDriver;

int main(void) {

    SensorDriver sensorDrivers = {
      
      "adcValue", initializeSensor, readSensor  
    };
    
    if(sensorDrivers.init()) {
        printf("Initialization of sensor is successful..\n");

        float data = sensorDrivers.read();
        printf("Sensor reading: %0.2f\n", data);
    } else {

        printf("Sensor initialization failed! \n");
        return 1;
    }
    
    return 0;               // Indicate successful execution (or) programme completes successfully..
}

// Funciton definition.
int initializeSensor(void) {
    
    // SET SYSTEM CLOCK;
    // CONFIG_ADC_CLK;
    // CONFIG_ADC_CH0;
    // CONFIG_SAMPLING_TIME;
    // CONFIG_ISR;
    // EN_ISR;
    
    return 1;
}

float readSensor(void) {
    
    float value = 5.0f;
    
    return value * 4.2f;
}