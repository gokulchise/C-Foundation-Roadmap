#include <stdio.h>

#define LIMIT       5 

/*! Function declaration */
int calculateSum(const int data[], int length);

int main(void) {
    
    int readings[LIMIT] = {10, 20, 30, 40, 50};

    /*! Find-out length of an array (readings[LIMIT]) */
    int len = (sizeof(readings) / sizeof(readings[0]));         
    
    /*! Call the computation function. */
    int result = calculateSum(readings, len);
    
    //! Display the output on the console window..
    printf("Sum : %d\n", result);
    
    return 0;                   //< Indicate successful execution (or) programe completes successfully..
}

/*! Function definition */
int calculateSum(const int data[], int length) {
    
    int iCount; 
    int sum = 0;
    for (iCount = 0; iCount < length; iCount ++) {
        
        sum = sum + data[iCount];
    }
    
    return sum;
}