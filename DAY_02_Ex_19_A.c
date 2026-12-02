#include <stdio.h>

#define LIMIT       6 
#define MAX_TEMP    30

int main(void) {
    
    int temperature[LIMIT] = { 22, 35, 28, 34, 31, 29 };
    int highCount = 0;
    int iCount;
    
    for (iCount = 0; iCount < LIMIT; iCount++) {
        
        if(temperature[iCount] > MAX_TEMP) {                         //< Compare the tempData with tempMax limit >
            
            highCount ++;                                       //< then count highTemp values occurance >
            
        }
            
    }
    
    /*! Displays the output on the console window. */
    printf("High temperature count is : %d\n", highCount);
    
    return 0;                                                   //< Indicates successful excution (or) programe completes successfully. >
    
}