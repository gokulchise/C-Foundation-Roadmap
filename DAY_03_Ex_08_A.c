#include <stdio.h>

#define LIMIT           5

/*! Function declaration */
int findMaximum(int m, int value);

int main(void) {
    
    int numbers[LIMIT] = {12, 45, 23, 67, 34};
    
    int iCount;
    int max = numbers[0];

    /*! iterate the for-loop and execute the "findMaximum()" to find-out max value */
    for(iCount = 1; iCount < LIMIT; iCount++) {
        
        max = findMaximum(max, numbers[iCount]);
    }

    /*! display the max value on the console window */
    printf("Max: %d\n", max);
    
    return 0;                   //< Indicate successful exeuction (or) programme completes successfully.
}

/*! Function definition */
int findMaximum(int m, int value) {
    
    return (m <= value) ? value : m;
}