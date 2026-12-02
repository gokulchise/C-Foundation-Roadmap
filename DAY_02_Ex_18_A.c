#include <stdio.h>

#define LIMIT           6 
#define HIGH_TEMP       30

int main(void) {
    
    int temperature[LIMIT] = {22, 25, 28, 34, 31, 29};
    int iCount;
    int highTemp = 0;
    int found = 0;
    
    for (iCount = 0; iCount < LIMIT; iCount ++) {   /*! run the loop upto tempData limit */
        
        if(temperature[iCount] > HIGH_TEMP) {       /*! compare each value by its threshold value */
            
            highTemp = temperature[iCount];         /*! If any tempData goes above threshold value "stop" the loop using "break" */
            found = 1;
            break;
            
        }
    }
    
    /*! display the high temperature based on condition checking */
    if(found) {
        
        printf("High Temp : %d\n", highTemp);  
        
    } else {
        
        printf("No high temprature found.\n");
        
    }
    
    
    return 0;                   // Indicates successful execution (or) programme completes succcessfully..
}
