#include <stdio.h>
#include <stdint.h>

#define SENSOR_COUNT        3 

#define STATUS_LOW          0 
#define STATUS_NORMAL       1 
#define STATUS_HIGH         2 

#define TEMP_MIN_LIMIT      20.0f 
#define TEMP_MAX_LIMIT      40.0f 

#define GET_STATUS(_cTemp)  ((_cTemp < TEMP_MIN_LIMIT) ? STATUS_LOW : \
                             ((_cTemp <= TEMP_MAX_LIMIT) ? STATUS_NORMAL : STATUS_HIGH)) 
                            
#define UPDATE_STATUS(_lC,_mC,_hC,_status)  ((_status == STATUS_LOW) ? _lC++ : \
                                            ((_status == STATUS_NORMAL) ? _mC++ : _hC++))
// Structure declaration:
// - Calibration structure 
typedef struct {
    float gain;
    float offset;
    
} stCalibration;

// - Configuration structure 
typedef struct {
    int sensorID;
    float rawTemperature;
    stCalibration calibration;
    float calibratedTemperature;
    int status;
    
} stTemperatureSensor;

// Function delcaration :
static inline int getSensorStatus(float temperature);

int main(void) {
    
    // Structure definition :
    stTemperatureSensor tSensor[SENSOR_COUNT] = {
      
      {1, 30.0f, {1.05f, 1.5f}, 0.0f, STATUS_NORMAL},       // tSensor[0]
      {2, 35.0f, {0.95f, -2.0f}, 0.0f, STATUS_NORMAL},      // tSensor[1]
      {3, 42.0f, {1.10f, 0.5f}, 0.0f, STATUS_NORMAL}        // tSensor[2]
        
    };
    
    const char *const txtStatus[SENSOR_COUNT] = {
        "LOW",
        "NORMAL",
        "HIGH"
        
    };
    
    // Create structure pointer here..
    stTemperatureSensor *sensorPtr = tSensor;               // *sensorPtr -> points to the base address of tSensor[]..
    
    uint8_t loCount = 0;
    uint8_t midCount = 0;
    uint8_t hiCount = 0;
    
    uint8_t iCount;
    
    for (iCount = 0; iCount < SENSOR_COUNT; iCount ++) {
        
        sensorPtr->calibratedTemperature = ((sensorPtr->rawTemperature * sensorPtr->calibration.gain) + sensorPtr->calibration.offset);
        // Findout the status of calibratedTemperature.. < 20 -> low, >=20 && <40 -> normal, >=40 = high 
        //sensorPtr->status = GET_STATUS(sensorPtr->calibratedTemperature);   
        sensorPtr->status = getSensorStatus(sensorPtr->calibratedTemperature);
        UPDATE_STATUS(loCount, midCount, hiCount,sensorPtr->status);
        
        printf("Sensor ID               : %d\n", sensorPtr->sensorID);
        printf("Raw Temperature         : %.2f C\n", sensorPtr->rawTemperature);
        printf("Calibration Gain        : %.2f \n", sensorPtr->calibration.gain);
        printf("Calibration Offset      : %.2f C\n", sensorPtr->calibration.offset);
        printf("Calibrated Temperature  : %.2f C\n", sensorPtr->calibratedTemperature);
        printf("Status                  : %s\n", txtStatus[sensorPtr->status]);
        printf("\n");
        
        sensorPtr++;                                    // Increment the pointed address by one.. Ex: tSensor[0] to tSensor[1] then tSensor[2]..
        
    }
    
    // Display the summary of results:
    printf("---- SENSOR SUMMARY ---- \n");
    printf("Total Sensors   : %d\n", SENSOR_COUNT);
    printf("LOW             : %d\n", loCount);
    printf("NORMAL          : %d\n", midCount);
    printf("HIGH            : %d\n", hiCount);
    
    return 0;               // Indicate successful execution (or) programme completes successfully..
}

static inline int getSensorStatus(float temperature) {
    
    if (temperature < TEMP_MIN_LIMIT) {
        return STATUS_LOW;
    } else if (temperature <= TEMP_MAX_LIMIT) {
        return STATUS_NORMAL;
    } else {
        return STATUS_HIGH;
    }
}
