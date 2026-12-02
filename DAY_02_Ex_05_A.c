#include <stdio.h>
#include <stdbool.h>

#define MIN_TEMP        10
#define MAX_TEMP        50
#define MIN_VOLT        3000
#define MAX_VOLT        3600

#define CHECK_TEMP(_t)      ((_t >= MIN_TEMP) && (_t <= MAX_TEMP))
#define CHECK_VOLT(_v)      ((_v >= MIN_VOLT) && (_v <= MAX_VOLT))
#define CHECK_FAULT(_data)  (_data ? true : false)

int main(void) {
    
    int temperature, voltage, sensorFault;
    
    /*! Prompt user to input a temperature data. */
    printf("Temperature: ");
    if(scanf("%d", &temperature) != 1) {            // Input validation check..
    
        printf("Invalid input! \n");
        return 1;
        
    }
    
    /*! Prompt user to input a voltage value interms of mV. */
    printf("Voltage (mV) : ");
    if(scanf("%d", &voltage) != 1) {                // Input validation check..
    
        printf("Invalid input! \n");
        return 2;
        
    }
    
    /*! Prompt user to input a sensorFault satus. */
    printf("Sensor fault (0/1) : ");
    if(scanf("%d", &sensorFault) != 1) {            // Input validation check..
    
        printf("Invalid input! \n");
        return 3;
        
    }
    
    /*! Check the valid sensor fault input. */
    if ((sensorFault != 0) && (sensorFault != 1)) {
        
    printf("Invalid sensor fault status!\n");
    return 4;
    
    }

    /*! Condition checking step */
    if(CHECK_TEMP(temperature) && CHECK_VOLT(voltage) && CHECK_FAULT(!sensorFault)) {
        
        
        printf("System operaing normally \n");
        
    } else {
        
        printf("Warning: Check operating conditions \n");
        
    }
    
    return 0;                                   // Indicate successful execution..
}
