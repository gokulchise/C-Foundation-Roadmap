#include <stdio.h>

#define SENSOR_COUNT          2 

const char *tName = "Temperature Sensor";
const char *vName = "Voltage Sensor";

// Structure declaration..
typedef struct {
    
    const char *name;
    int (*init) (void);
    float (*read) (void);
    
}sensor_driver;


// Funciton declaration..

int init_temperatureSensor(void);
int init_voltageSensor(void);

float read_temperatureSensor(void);
float read_voltageSensor(void);


int main(void) {
    
    // Structure definition here..
    sensor_driver SensorDrivers[SENSOR_COUNT] = {
      {tName, init_temperatureSensor, read_temperatureSensor},
      {vName, init_voltageSensor, read_voltageSensor}
    };
    
    int iCount;
    float data[SENSOR_COUNT];
    int status[SENSOR_COUNT];
    for (iCount = 0; iCount < SENSOR_COUNT; iCount ++) {
        
        status[iCount] = SensorDrivers[iCount].init();
        
        if(status[iCount] == 1) {
            
            printf("%20s is available \n", SensorDrivers[iCount].name);           //! This useful when your embedded application needs to monitor multiple hardware drivers..
            printf("%20s : initialized SUCCESS\n", SensorDrivers[iCount].name);

            data[iCount] = SensorDrivers[iCount].read();
            printf("%20s : Reading = %0.2f\n", SensorDrivers[iCount].name, data[iCount]);
            
        } else {
            
            printf("%20s : initialized FAILED\n", SensorDrivers[iCount].name);
        }
    }
    
    return 0;               // Indicate successful execution..
}

// Function definition..
int init_temperatureSensor(void) {
    
    int status = 0;
    
    // Initialization of temperature sensor here..
    
    status = 1;
    
    return status;
}

int init_voltageSensor(void) {
    
    int status = 0;
    
    // Initialization of voltage sensor here..
    
    return status;
    
}

float read_temperatureSensor(void) {
    
    float val = 35.5f;
    
    return val;
}

float read_voltageSensor(void) {
    
    float val = 3.3f;
    
    return val;
}