#include <stdio.h>

#define SENSOR_COUNT            3 

// Structure declaration:
typedef struct {
    
    int sensorID;
    float rawTemperature;
    float calibrationOffset;
    float calibratedTemperature;
    
} TemperatureSensor;

int main(void) {
    
    TemperatureSensor sConfig[SENSOR_COUNT] = { 
        
        {1, 30.0f, 1.5f, 0.0f},                         // sConfig[0]
        {2, 35.0f, -2.0f, 0.0f},                        // sConfig[1]
        {3, 28.0f, 0.5f, 0.0f}                          // sConfig[2]
        
    };
    
    float adjOffset[SENSOR_COUNT] = {0.5f,              // adjOffset[0]
                                    1.0f,               // adjOffset[1]
                                    -0.2f};             // adjOffset[2]
    
    int iCount;
    
    for (iCount = 0; iCount < SENSOR_COUNT; iCount++) {
        
        TemperatureSensor *const sensorPtr = &sConfig[iCount];                      // Constant pointer -> points to the corresponding sensor configuration..
        
        sensorPtr->calibrationOffset = sensorPtr->calibrationOffset + adjOffset[iCount];    // Compute the updated offset value from adding initial + adjustment value..              
        sensorPtr->calibratedTemperature = sensorPtr->rawTemperature + sensorPtr->calibrationOffset;    // Calculate calibratedTempreature on this line..
        
        printf("Sensor ID               : %d\n", sensorPtr->sensorID);
        printf("Raw Temperature         : %.2f C\n", sensorPtr->rawTemperature);
        printf("Updated Offset          : %.2f C\n", sensorPtr->calibrationOffset);
        printf("Calibrated Temperature  : %.2f C\n", sensorPtr->calibratedTemperature);
        printf("\n");
        
    }
    
    
    return 0;               // Indicate successful execution (or) programme completes successfully..
}
