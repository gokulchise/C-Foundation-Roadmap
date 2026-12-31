#include <stdio.h>

int main(void) {
    
    int n;
    int factorial = 1;
    
    /*! Ask user to enter non-negative integer */
    printf("Enter non-negative number: ");
    
    /*! Read, store and validate the inputs */
    if ( scanf("%d", &n) != 1 ) {
        
        printf("Invalid input!\n");
        return 1;
        
    }
    
    if (n < 0) {
        
        printf("Please, enter non-negative input only.. \n");
        return 2;
        
    }
    
    /*! Execute the factorial finding step */
    for (int iCount = 1; iCount <= n; iCount ++) {
        
        factorial = factorial * iCount;
        
    }
    
    /*! displays the output on the console window */
    printf("Factorial = %d \n", factorial);
    
    return 0;                           /*! Indicate successful exeuction. */
}
