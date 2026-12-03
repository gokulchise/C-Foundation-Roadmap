#include <stdio.h>

#define SENSOR_COUNT        3 

// Structure declaration:
typedef struct {
    
    int sensorID;
    float rawTemperature;
    float calibrationOffset;
    float calibratedTemperature;
    
} TemperatureSensor;

int main(void) {
    
    
    // Structure definition:
    TemperatureSensor sensors[3] = {
        
      {1, 35.0f, 2.5f, 0.0f},
      {2, 28.0f, 1.5f, 0.0f},
      {3, 40.0f, -1.0f, 0.0f}
        
    };

    TemperatureSensor *sensorPtr;

    int iCount;
    
    for (iCount = 0; iCount < SENSOR_COUNT; iCount ++) {
        
        sensorPtr = &sensors[iCount];
        
        sensorPtr->calibratedTemperature = sensorPtr->rawTemperature + sensorPtr->calibrationOffset;
        
        printf("Sensor ID               : %d\n", sensorPtr->sensorID);
        printf("Raw Temperature         : %.2f C\n", sensorPtr->rawTemperature);
        printf("Calibration Offset      : %.2f C\n", sensorPtr->calibrationOffset);
        printf("Calibrated Temperature  : %.2f C\n", sensorPtr->calibratedTemperature);
        printf("\n");
    }
    
    return 0;                   // Indicate successful execution (or) programme completes successfully..
}
