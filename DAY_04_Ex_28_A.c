#include <stdio.h>

#define SENSOR_COUNT        2 
#define RAW_TEMP_1          30.00f 
#define CALIB_OFFSET_1      2.50f 
#define RAW_TEMP_2          40.00f 
#define CALIB_OFFSET_2      -1.20f


// Structure declaration..
// 1. Sensor configuration..
typedef struct{
    
    float rawTemperature;
    float calibrationOffset;
    
} SensorConfig;

// 2. Sensor Driver interface:
typedef struct{
    
    const char *name;           // Sensor name identification..
    int (*read) (void *context, float *temperature);
    void *context;
    
} SensorDriver;

// Function declaration..
int read_temperature(void *context, float *temperature);

int main(void) {
    
    // Structure definition..
    SensorConfig sConfig[SENSOR_COUNT] = {
      
      { RAW_TEMP_1, CALIB_OFFSET_1 },
      { RAW_TEMP_2, CALIB_OFFSET_2 }
        
    };
    
    SensorDriver sDrivers[SENSOR_COUNT] = {
        
      { "Temperature Sensor 1", read_temperature, &sConfig[0] },
      { "Temperature Sensor 2", read_temperature, &sConfig[1] }
        
    };
    
    int iCount;
    float calibratedTemperature; 
    int status;
    
    for (iCount = 0; iCount < SENSOR_COUNT; iCount ++) {
        
        status = sDrivers[iCount].read(sDrivers[iCount].context, &calibratedTemperature);

        if (status) {
        
            printf("Sensor name             : %s\n", sDrivers[iCount].name);
            printf("Raw Temperature         : %.2f C\n", sConfig[iCount].rawTemperature);
            printf("Calibration Offset      : %.2f C\n", sConfig[iCount].calibrationOffset);
            printf("Calibrated Tempreatuer  : %.2f C\n", calibratedTemperature);
            printf("\n");           // Go to the new line..
        } else {

            printf("Reading \"%s\" FAILED! \n", sDrivers[iCount].name);
            printf("\n");
        }
        
    }
    
    return 0;                   // Indicate successful execution..
}

// Function definition..
int read_temperature (void *context, float *temperature) {
    
    if( (context == NULL) || (temperature == NULL)) {
        
        return 0;
    }
    
    SensorConfig *config = (SensorConfig*)context;
    
    *temperature = config->rawTemperature + config->calibrationOffset;

    return 1;
}
