#include <stdio.h>

#define MIN_VOLTAGE         3.0f
#define MAX_VOLTAGE         3.6f
#define MIN_TEMP            10
#define MAX_TEMP            50

int main(void) {
    
    int temperature;
    float voltage;
    
    /*! Prompt user to input a temperature data. */
    printf("Enter the temperatue(in Celsius 10 - 50): ");
    if(scanf("%d", &temperature) != 1) {            // Temperature input validation step..
    
        printf("Invalid input! \n");
        return 1;
        
    }
    
    /*! Prompt user to input a voltage value. */
    printf("Enter the voltage(3.0 - 3.6V): ");
    if(scanf("%f", &voltage) != 1)  {               // Voltage input validation step..
    
        printf("Invalid input! \n");
        return 2;
        
    }
    
    /*! Condition checking step. */
    if ((temperature >= MIN_TEMP) && (temperature <= MAX_TEMP) && (voltage >= MIN_VOLTAGE) && (voltage <= MAX_VOLTAGE)) {
        
        printf("System operating normally \n");
        
    } else {
        
       printf("Warning: Operating limit exceeded \n");
       
    }
    
}
