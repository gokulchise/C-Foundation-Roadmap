#include <stdio.h>

int main(void) {
    
    int n;
    
    /*! prompt user for input data */
    printf("Enter a positive integer: ");
    
    /*! read, store and validate the input */
    if (scanf("%d", &n) != 1 ) {
        
        printf("Invalid input! \n");
        return 1;
        
    }
    
    if (n < 0) {
        
        printf("Please enter a positive integer. \n");
        return 2;
        
    }
    
    int sum = 0;
    /*! Do sum upto 'n' limit */
    for (int iCount = 1; iCount <= n; iCount ++) {
        
        sum = sum + iCount;
        
    }
    
    /*! displays the output on the console window */
    printf("Sum = %d \n", sum);
    
    return 0;                           /*! Indicate successful exeuction.. */
}