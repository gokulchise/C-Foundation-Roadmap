#include <stdio.h>

#define LIMIT   5  

/*! Function declaration */
int findMinimum(int , int);

int main(void) {
    
    int numbers[LIMIT] = {12, 45, 23, 67, 34};
    int iCount; 
    int min = numbers[0];

    /*! iterate the for-loop and execute the "findMinimum()" to find-out min value */
    for (iCount = 1; iCount < LIMIT; iCount ++) {
        
        min = findMinimum(min, numbers[iCount]);
        
    }
    
    //! display the output value on the console window..
    printf("Min: %d\n", min);
    
    return 0;                   //< Indicate successful execution (or) programme completes successfully.
}

/*! Function definition */
int findMinimum(int n1, int n2) {
    
    return (n1 <= n2 ? n1 : n2);
    
}