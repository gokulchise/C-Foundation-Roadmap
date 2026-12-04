
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

#define SENSOR_COUNT        3 

#define TEMP_MIN_LIMIT      20.0f 
#define TEMP_MAX_LIMIT      40.0f 

// Enum and Structure declarations..
// Driver return codes:
typedef enum {
    DRIVER_OK = 0,
    DRIVER_ERROR,
    DRIVER_INVALID_PARAM,
    DRIVER_NOT_INITIALIZED
    
} eDriverResult;

// Temperature status 
typedef enum {
    TEMP_LOW = 0,
    TEMP_NORMAL,
    TEMP_HIGH
    
} eTemperatureStatus;

// Calibration structure 
typedef struct {
    float gain;
    float offset;
    
} stCalibration;

// Hardware read callback
typedef eDriverResult (*TemperatureReadCallback) ( void *context, float *rawTemperature);

// Simulated hardware sensor structure:
typedef struct {
    float simulatedTemperature;
    
} stSimulatedSensor;

// Driver configuration 
typedef struct {
    stCalibration calibration;
    TemperatureReadCallback readCallback;
    uint8_t sensorID;
    void *context;
    
} stTemperatureConfig;

// Driver object 
typedef struct {
    stTemperatureConfig config;
    float rawTemperature;
    float calibratedTemperature;
    eTemperatureStatus status;
    uint8_t initialized;
    
} stTemperatureDriver;

// Function declaration:
eDriverResult Temperature_Init (stTemperatureDriver *driver, const stTemperatureConfig *config);

eDriverResult Temperature_Process (stTemperatureDriver *driver);

eDriverResult Simulated_sensorRead (void *context, float *rawTemperature);

static inline eTemperatureStatus temperature_GetStatus(float temperature);

const char *Temperature_textStatus(eTemperatureStatus status);

// Main application:
int main(void) {
    
    stSimulatedSensor sSensor[SENSOR_COUNT] = {
      
      {30.0f},                                                          // sSensor[0]
      {35.0f},                                                          // sSensor[1]
      {42.0f}                                                           // sSensor[2]
        
    };
    
    stTemperatureConfig sConfig[SENSOR_COUNT] = {
      
      {{1.05f, 1.50f}, Simulated_sensorRead, 1, &sSensor[0]},           // sConfig[0]
      {{0.95f, -2.00f}, Simulated_sensorRead, 2, &sSensor[1]},          // sConfig[1]
      {{1.10f, 0.50f}, Simulated_sensorRead, 3, &sSensor[2]}            // sConfig[2]
        
    };
    
    stTemperatureDriver sDriver[SENSOR_COUNT] = {0};
    
    eDriverResult result;
    
    uint8_t lowCount = 0;
    uint8_t normalCount = 0;
    uint8_t highCount = 0;
    uint8_t iCount;
    
    printf("----- Temperature Driver System ----- \n");
    
    // Initialize all drivers..
    for (iCount = 0; iCount < SENSOR_COUNT; iCount ++) {
        
        result = Temperature_Init(&sDriver[iCount], &sConfig[iCount]);
        
        if (result != DRIVER_OK) {
            
            printf("Sensor %u initialization failed: Error Code : %u \n", (unsigned)sDriver[iCount].config.sensorID, (unsigned)result);
            
            return 1;
        }
    }
        
    for (iCount = 0; iCount < SENSOR_COUNT; iCount++) {
        
        result = Temperature_Process(&sDriver[iCount]);
        
        if (result != DRIVER_OK) {
            
            printf("Sensor %u processing failed: Error Code : %u \n", (unsigned) sDriver[iCount].config.sensorID, (unsigned) result);
            
            continue;
        }
        
        printf("Sensor ID                       : %u \n", sDriver[iCount].config.sensorID);
        printf("Raw Temperature                 : %.2f C\n", sDriver[iCount].rawTemperature);
        printf("Calibrated Temperature          : %.2f C\n", sDriver[iCount].calibratedTemperature);
        printf("Status                          : %s \n", Temperature_textStatus(sDriver[iCount].status));
        printf("Driver Result                   : OK \n\n");
        
        switch(sDriver[iCount].status) {
            
            case TEMP_LOW:
                lowCount++;
                break;
                
            case TEMP_NORMAL:
                normalCount++;
                break;
            
            case TEMP_HIGH:
                highCount++;
                break;
            default:
                break;
        }
        
        
    } 
    
    // Display summary:
    printf("---- SENSOR SUMMARY ---- \n");
    printf("Total Sensors           : %d\n", SENSOR_COUNT);
    printf("LOW                     : %u\n", (unsigned)lowCount);
    printf("NORMAL                  : %u\n", (unsigned)normalCount);
    printf("HIGH                    : %u\n", (unsigned)highCount);
        
        
    
    
    return 0;               // Indicate successful execution (or) programme completes successsfully..
}

eDriverResult Temperature_Init( stTemperatureDriver *driver, const stTemperatureConfig *config) {
    
    // Check valid address..
    if (driver == NULL || config == NULL) {
        
        return DRIVER_INVALID_PARAM;
    }
    
    if (config->readCallback == NULL || config->context == NULL) {
        
        return DRIVER_INVALID_PARAM;
    }
    
    driver->config = *config;                   // Copy all configuration details from configuration structure to driver structure..
    driver->rawTemperature = 0.0f;
    driver->calibratedTemperature = 0.0f;
    driver->status = TEMP_NORMAL;
    
    driver->initialized = 1U;
    
    return DRIVER_OK;
}

eDriverResult Temperature_Process (stTemperatureDriver *driver) {
    
    if (driver == NULL) {
        
        return DRIVER_INVALID_PARAM;
    }
    
    if (driver->config.context == NULL || driver->config.readCallback == NULL) {
        
        return DRIVER_INVALID_PARAM;
    }
    
    if (driver->initialized != 1U) {
        
        return DRIVER_NOT_INITIALIZED;
    }
    
    float rawTemp = 0.0f;
    eDriverResult result;
    
    result = driver->config.readCallback(driver->config.context, &rawTemp);
    
    if (result != DRIVER_OK) {
        
        return result;
    }
    
    // Apply calibration..
    float calibratedValue= ((rawTemp * driver->config.calibration.gain) + driver->config.calibration.offset);
    
    eTemperatureStatus newStatus = temperature_GetStatus(calibratedValue);
    
    driver->rawTemperature = rawTemp;
    driver->calibratedTemperature = calibratedValue;
    driver->status = newStatus;
    
    return DRIVER_OK;
}

eDriverResult Simulated_sensorRead (void *context, float *rawTemperature) {
    
    if (context == NULL || rawTemperature == NULL) {
        
        return DRIVER_INVALID_PARAM;
    }
    
    stSimulatedSensor *sensor = (stSimulatedSensor*) context;
    
    *rawTemperature = sensor->simulatedTemperature;
    
    return DRIVER_OK;
}

static inline eTemperatureStatus temperature_GetStatus (float temperature) {
    
    if (temperature < TEMP_MIN_LIMIT) {
        return TEMP_LOW;
    } else if (temperature <= TEMP_MAX_LIMIT) {
        return TEMP_NORMAL;
    } else {
        return TEMP_HIGH;
    }
}

const char *Temperature_textStatus (eTemperatureStatus status) {
    
    switch (status) {
        
        case TEMP_LOW:
            return "LOW";
        case TEMP_NORMAL:
            return "NORMAL";
        case TEMP_HIGH:
            return "HIGH";
        default:
            return "UNKNOWN";
        
    }
}

