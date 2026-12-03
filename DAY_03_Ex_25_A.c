#include <stdio.h>

#define SENSOR_COUNT        2 

// Structure declaration
typedef struct {
    
    const char *name;
    int (*init) (void);
    float (*read) (void);
    
}SensorDriver;

// Function declaration..
int init_temperatureSensor(void);
int init_voltageSensor(void);

float read_temperatureSensor(void);
float read_voltageSensor(void);

int main(void) {
    
    // Definition of structure..
    SensorDriver sensorDrivers[SENSOR_COUNT] = {
      { "Temperature Sensor", init_temperatureSensor, read_temperatureSensor},
      { "Voltage sensor", init_voltageSensor, read_voltageSensor}
    };
    
    int iCount;
    float data[2] = {0.0f, 0.0f};

    /*! Execute two functions using corresponding function pointers */
    for(iCount = 0; iCount < SENSOR_COUNT; iCount++) {
        
        if(sensorDrivers[iCount].init()) {
            
            printf("%s initialied successfully\n", sensorDrivers[iCount].name);
            data[iCount] = sensorDrivers[iCount].read();

        } else {

            printf("%s initialization failed\n", sensorDrivers[iCount].name);

        }
    }
    
    printf("\n");

    // Display the data-reading on the console window..
    for(iCount = 0; iCount < SENSOR_COUNT; iCount ++) {
        
        printf("%s = %0.2f\n", sensorDrivers[iCount].name, data[iCount]);
    }
    
    return 0;               // Indicate successful exeuction (or) programme completes successfully..
}

// Function definition..
int init_temperatureSensor(void) {
    
    return 1;
}

int init_voltageSensor(void) {
    
    return 1;
}

float read_temperatureSensor(void) {
    
    return (35.5f);
}

float read_voltageSensor(void) {
    
    return (3.3f);
}