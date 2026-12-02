#include <stdio.h>

#define TEMP_HIGH_THRESHOLD         30 

/*! Function declaration */
int isTempHigh(int temp);

int main(void) {
    
    int temperature;
    
    temperature = 25;
    //! Call and execute the isTempHigh() and check whether temp is high or normal.
    if(isTempHigh(temperature)) {
        
        printf("Temperature : %d is HIGH\n", temperature);

    } else {
        
        printf("Temperature : %d is NORMAL\n", temperature);

    }
        
    temperature = 35;
    //! Call and execute the isTempHigh() and check whether temp is high or normal.
    if(isTempHigh(temperature)) {
        
        printf("Temperature : %d is HIGH\n", temperature);

    } else {
        
        printf("Temperature : %d is NORMAL\n", temperature);

    }
    
    return 0;                   //< Indicates successful execution (or) programe completes successfully. >
}

/*! Function definition */
int isTempHigh(int temp) {

    return (temp > TEMP_HIGH_THRESHOLD); 
    
}
