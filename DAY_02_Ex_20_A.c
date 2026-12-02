#include <stdio.h>

#define LIMIT       6 

int main(void) {
    
    int temperature[LIMIT] = {22, 35, 28, 34, 31, 29};
    int minTemp, maxTemp;
    int iCount;
    
    minTemp = temperature[0];
    maxTemp = minTemp;
    
    for (iCount = 1; iCount < LIMIT; iCount++) {
        
        if (minTemp > temperature[iCount])
            minTemp = temperature[iCount];
            
        if (maxTemp < temperature[iCount])
            maxTemp = temperature[iCount];
        
    }
    
    /*! Displays the output on the console window. */
    printf("Min temperature: %d\n", minTemp);
    printf("Max temperature: %d\n", maxTemp);
    
    return 0;                   //< Indicate successful execution (or) Program completes successfully. >
}