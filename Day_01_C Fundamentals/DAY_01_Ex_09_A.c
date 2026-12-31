#include <stdio.h>

#define START_NUM       1 
#define END_NUM         10 

int main(void) {
    
    int n;
    
    /*! Ask the user to enter a integer */
    printf("Enter a number: ");
    
    /*! read, store and validate the input number */
    if (scanf("%d", &n) != 1) {
        
        printf("Invalid input!\n");
        return 1;
        
    }
    
    int product = 0;
    
    /*! Compute and exeucte the multipication table for given number */
    for (int iCount = START_NUM; iCount <= END_NUM; iCount ++) {
        
        product = n*iCount;
        printf("%2d x %2d = %2d \n", n, iCount, product);
    }
    
    return 0;                   /*! Indicate successful execution */
}
