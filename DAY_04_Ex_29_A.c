#include <stdio.h>

#define SENSOR_COUNT         3 

// Structure declaration:
// - SensorConfig structure:
typedef struct {
    
    float rawValue;         // To store the raw value like 35.0C
    float parameter;        // To store the processing value like +2.5C 
    const char *unit;
    
} SensorConfig;

// - SensorDriver structure:
typedef struct {
    
    const char *name;                   // For sensor name identification..
    float (*process) (void *context);   // Function pointer for store the address of generic callback function()..
    void *context;                      // For pointing the particular sensor's configuration on runTime..
    
} SensorDriver;

// Function declaration..
float processTemperature(void *context);
float processVoltage(void *context);
float processPressure(void *context);

int main(void) {
    
    // Structure definition..
    SensorConfig sConfig[SENSOR_COUNT] = {
      
      {35.0f, 2.5f, "Celsius"},            // sConfig[0]
      {2.5f, 3.3f, "Voltage"},             // sConfig[1]
      {100.0f, 0.5f, "kPascal"}            // sConfig[2]
        
    };
    
    SensorDriver sDrivers[SENSOR_COUNT] = {
        
        {"Temeprature Senosr", processTemperature, &sConfig[0]},
        {"Voltage Sensor", processVoltage, &sConfig[1]},
        {"Pressure Sensor", processPressure, &sConfig[2]}
        
    };
    
    int iCount;
    float processedValue; 
    
    for (iCount = 0; iCount < SENSOR_COUNT; iCount ++) {
        
        processedValue = sDrivers[iCount].process(sDrivers[iCount].context);
        
        printf("%s\n", sDrivers[iCount].name);
        printf("Raw Value       : %.2f %s\n", sConfig[iCount].rawValue, sConfig[iCount].unit);
        printf("parameter       : %.2f \n", sConfig[iCount].parameter);
        printf("Processed Value : %.2f %s\n", processedValue, sConfig[iCount].unit);
        printf("\n");
        
    }
    
    return 0;                   // Indicate successfule execution..
}


// Function definition..
float processTemperature(void *context) {
     
    if (context == NULL)
    {
        return 0.0f;
    }  

    SensorConfig *tProcess = (SensorConfig*)context;
    
    return tProcess->rawValue + tProcess->parameter;
    
}

float processVoltage(void *context) {

    if (context == NULL)
    {
        return 0.0f;
    }  

    SensorConfig *vProcess = (SensorConfig*) context;
    
    return vProcess->rawValue * vProcess->parameter;
    
}

float processPressure(void *context) {

    if (context == NULL)
    {
        return 0.0f;
    }

    SensorConfig *pProcess = (SensorConfig*) context;
    
    return pProcess->rawValue * pProcess->parameter;
    
}
