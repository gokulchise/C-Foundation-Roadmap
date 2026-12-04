#include <stdio.h>

#define SENSOR_COUNT            5 

#define STATUS_LOW              0 
#define STATUS_NORMAL           1 
#define STATUS_HIGH             2 

#define TEMP_MIN_LIMIT          20.00f 
#define TEMP_MAX_LIMIT          40.00f



// Structure declaration:
typedef struct {
    
    int sensorID;
    float temperature;
    int status;
    
} TemperatureSensor;

int main(void) {
    
    // Structure Definition:
    TemperatureSensor sensors[SENSOR_COUNT] = {
        
        {1, 28.5f, STATUS_NORMAL},
        {2, 35.0f, STATUS_NORMAL},
        {3, 42.5f, STATUS_NORMAL},
        {4, 18.0f, STATUS_NORMAL},
        {5, 50.0f, STATUS_NORMAL}
        
    };
    
    const char *statusText[] = {
        
      "LOW", 
      "NORMAL",
      "HIGH" 
      
    };
    
    int iCount;
    int lowCount = 0;
    int normalCount = 0;
    int highCount = 0;
    
    for (iCount = 0; iCount < SENSOR_COUNT; iCount++) {
        
        if (sensors[iCount].temperature < TEMP_MIN_LIMIT) {
            
            lowCount +=1;
            sensors[iCount].status = STATUS_LOW;
            
        } else if (sensors[iCount].temperature <= TEMP_MAX_LIMIT)  {
            
            normalCount += 1;
            sensors[iCount].status = STATUS_NORMAL;
            
        } else {
            
            highCount += 1;
            sensors[iCount].status = STATUS_HIGH;
            
        }
        
        printf("Sensor ID       : %d \n", sensors[iCount].sensorID);
        printf("Temperature     : %.2f C\n", sensors[iCount].temperature);
        printf("Status          : %s \n", statusText[sensors[iCount].status]);
        printf("\n");
    }
    
    printf("---- SENSOR SUMMARY ----- \n");
    printf("Total Sensors       : %d \n", SENSOR_COUNT);
    printf("LOW                 : %d \n", lowCount);
    printf("NORMAL              : %d \n", normalCount);
    printf("HIGH                : %d \n", highCount);
    
    return 0;               // Indicate successful exeuciton (or) programme completes successfully..
}

