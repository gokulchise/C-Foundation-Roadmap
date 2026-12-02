#include <stdio.h>

#define SENSOR_OK                   0
#define DISCONNECTED                1
#define OUT_OF_RANGE                2


int main(void) {
    
    int sensorStatus;
    
    /*! Ask user to enter the sensor's status */
    printf("Input sensorStatus: ");
    if(scanf("%d", &sensorStatus) != 1) {
        
        printf("Invalid Input!\n");
        return 1;
        
    }
    
    /*! Evaulate the results using switch-case */
    switch(sensorStatus) {
        
        case SENSOR_OK:
            printf("Sensor OK\n");
            break;
            
        case DISCONNECTED:
            printf("Sensor Disconnected\n");
            break;
            
        case OUT_OF_RANGE:  
            printf("Sensor Out-of-range\n");
            break;
            
        default:
            printf("Unknown sensor error\n");
    }
    
    return 0;                   // Programe completes successfully..
}