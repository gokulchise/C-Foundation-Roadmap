#include <stdio.h>

#define SENSOR_COUNT            3 
#define FAILED                  0 
#define PASSED                  1

// Strcture declaration:
// - Sensor configuration structure:
typedef struct {
    
    float rawValue;         // To store the raw value of the sensor..
    float parameter;        // To store the processing paramter of the sensor..
    const char *unit;       // To store the units of the sensor..
    
} SensorConfig;

// - Sensor Driver Interface:
typedef struct {
    
    const char *name;                                       // for sensor name identification..
    int (*init) (const void *context);                      // Callback function pointer for initialization and get the parameter of sensorConfig structure..
    int (*process) (const void *context, float *result);
    const void *context;                                    // Points to the corresponding sensor configuration data..
    
} SensorDriver;

// Function declaration:
// - Initialization:
int initTemperature(const void *context);
int initVoltage(const void *context);
int initPressure(const void *context);

// - Processing:
int processTemperature(const void *context, float *result);
int processVoltage(const void *context, float *result);
int processPressure(const void *context, float *result);

int main(void) {
    
    // Structure definition:
    const SensorConfig sConfig[SENSOR_COUNT] = {                                    // Make sensor configuration read-only by using "const"..
      
      {35.0f, 2.5f, "Celsius"},                                                     // sConfig[0]
      {2.5f, 3.3f, "Volts"},                                                        // sConfig[1]
      {100.0f, 0.5f, "kPa"}                                                         // sConfig[2]
        
    };
    
    SensorDriver sDriver[SENSOR_COUNT] = {
        
      {"Temperature Sensor", initTemperature, processTemperature, &sConfig[0]},     // sDriver[0]
      {"Voltage Sensor", initVoltage, processVoltage, &sConfig[1]},                 // sDriver[1]
      {"Pressure Sensor", initPressure, processPressure, &sConfig[2]}               // sDriver[2]
        
    };
    
    int initStatus;
    int processStatus;
    float result;
    int iCount;
    
    for (iCount = 0; iCount < SENSOR_COUNT; iCount++) {
        
        initStatus = sDriver[iCount].init(sDriver[iCount].context);
        
        if(initStatus) {
            
            printf("%s \n", sDriver[iCount].name);
            printf("Initialization          : SUCCESS\n");
            
            processStatus = sDriver[iCount].process(sDriver[iCount].context, &result);
            
            if(processStatus) {
                
                printf("Raw Value               : %.2f\n", sConfig[iCount].rawValue);
                printf("ProcessedValue          : %.2f %s\n", result, sConfig[iCount].unit);
                printf("\n");
            } else {
                
                printf("Processing              : FAILED\n");
                printf("\n");
            }
        } else {
            
            printf("%s \n", sDriver[iCount].name);
            printf("Initialization          : FAILED\n");
            printf("Processing              : SKIPPED\n");
            printf("\n");
        }
        
    }
    
    
    return 0;           // Indicate successful execution (or) programme completes successfully..
}


// Function definitions:
// - initialization functions:
int initTemperature(const void *context) {
    
    if (context == NULL) {       // Check its null pointer or not 
    
        return FAILED;
    }

    return PASSED;
    
}

int initVoltage(const void *context) {
    
    if (context == NULL) {       // Check its null pointer or not 
    
        return FAILED;
    }

    return FAILED;
    
}

int initPressure(const void *context) {

    if (context == NULL) {       // Check its null pointer or not 
    
        return FAILED;
    }

    return PASSED;
    
}

// - Processing functions:
int processTemperature(const void *context, float *result) {
    
    if((context == NULL) || (result == NULL)) {
        
        return FAILED;
    }
    
    const SensorConfig *config = (const SensorConfig*)context;         // Convert generic "void *" to "SensorConfig*"..
                                                                        // Processing functions only read the configuration data..
                                                                        // "const" -> prevents accidental modification of senosr configuration..
    
    *result = config->rawValue + config->parameter;
    
    return PASSED;
}

int processVoltage(const void *context, float *result) {
    
    if((context == NULL) || (result == NULL)) {
        
        return FAILED;
    }
    
    const SensorConfig *config = (const SensorConfig*)context;         // Convert generic "void *" to "SensorConfig*"..
    
    *result = config->rawValue * config->parameter;
    
    return PASSED;
}

int processPressure(const void *context, float *result) {

    if((context == NULL) || (result == NULL)) {
        
        return FAILED;
    }
    
    const SensorConfig *config = (const SensorConfig*)context;         // Convert generic "void *" to "SensorConfig*"..
    
    *result = config->rawValue * config->parameter;
    
    return PASSED;
    
}

