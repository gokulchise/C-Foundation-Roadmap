#include <stdio.h>

#define SENSOR_COUNT        3 

// Structure declaration:
// - Sensor Configuration Structure: 
typedef struct {
    
    int sensorID;
    float rawTemperature;
    float calibrationOffset;
    
} SensorConfig;

// - Sensor Result Structure:
typedef struct {
    
    int sensorID;
    float calibratedTemperature;
    
} SensorResult;

int main(void) {
    
    const SensorConfig config[SENSOR_COUNT] = {
      
      {1, 30.0f, 1.5f},                     // config[0]
      {2, 35.0f, -2.0f},                    // config[1]
      {3, 28.0f, 0.5f}                      // config[2]
        
    };
    
    SensorResult result[SENSOR_COUNT] = {0};        // Initialize the result array..
    
    //SensorResult *resultPtr;
    SensorResult *resultPtr = result;
    const SensorConfig *configPtr;                  // Read-only structure pointer..
    
    int iCount;
    
    for (iCount = 0; iCount < SENSOR_COUNT; iCount ++) {
        
        configPtr = &config[iCount];
        // resultPtr = &result[iCount];
        (resultPtr+iCount)->calibratedTemperature = configPtr->rawTemperature + configPtr->calibrationOffset;  
        // resultPtr->calibratedTemperature = configPtr->rawTemperature + configPtr->calibrationOffset;
        
        printf("Sensor ID                   : %d\n", configPtr->sensorID);
        printf("Raw temperature             : %.2f C\n", configPtr->rawTemperature);
        printf("Calibration Offset          : %.2f C\n", configPtr->calibrationOffset);
        printf("Calibrated Temperature      : %.2f C\n", (resultPtr+iCount)->calibratedTemperature);
        printf("\n");
    }
    
    
    return 0;                   // Indicate successful exeuction (or) programme completes successfully..
}