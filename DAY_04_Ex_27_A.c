#include <stdio.h>

#define RAW_TEMP        30.0f 
#define SENSOR_COUNT    2 

typedef struct {
    
    const char *name;                   // sensor name..
    float calibrationOffset;
    int (*read) (void *context, float *temperature);
    
}SensorDriver;

int read_sensor (void *context, float *temperature);

int main(void) {
    
    
    //structure definition
    SensorDriver sDriver[SENSOR_COUNT] ={
     
      {"Temperature Sensor 1", 2.5f, read_sensor},
      {"Temperature Sensor 2", -1.2f, read_sensor}
    };
    
    int iCount;
    float calibratedValue;
	int status;
    
    for(iCount = 0; iCount < SENSOR_COUNT; iCount ++) {
        
        status = sDriver[iCount].read(&sDriver[iCount], &calibratedValue);
		
		if (status) {
			
			printf("Sensor reading PASSED \n");
			printf("Sensor name         : %s\n", sDriver[iCount].name);
			printf("Raw Temperature     : %.2f C\n", RAW_TEMP);
			printf("Calibration offset  : %.2f C\n", sDriver[iCount].calibrationOffset);
			printf("Calibrated value    : %.2f C\n", calibratedValue);
			printf("\n");
			
		} else {
			
			printf("Sensor reading FAILED \n");
			
		}
    }
    
    return 0;
}


// Function definition:
int read_sensor (void *context, float *temperature) {
    
    if ((context == NULL) || (temperature == NULL)) {

        return 0;
    }

    SensorDriver *sensor = (SensorDriver*)context;
    
    *temperature = RAW_TEMP + sensor->calibrationOffset;
	
	return 1;
    
}