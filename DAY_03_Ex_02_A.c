#include <stdio.h>

/*! Function declaration */
void displayTemperature(int temperature);

int main(void) {
    
    int temperature;
    
    temperature = 25;
    displayTemperature(temperature);       //< Function call with parameter - "25" >
    
    temperature = 35;
    displayTemperature(temperature);       //< Function call with parameter - "35" >
    
    return 0;                              //< Indicate successful execution. >
}

/*! Function definition */
void displayTemperature(int temperature) {
    
    printf("Temperature: %d C\n", temperature);
    
}