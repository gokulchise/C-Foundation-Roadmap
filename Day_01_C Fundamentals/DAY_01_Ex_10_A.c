#include <stdio.h>
#include <stdlib.h>

int main(void) {
    
    int num, tNum;
    
    /*! Ask the user to enter number */
    printf("Enter a number: ");                 /*! -246 */ 
    
    /*! read, store and validate the input */
    if (scanf("%d", &num) != 1) {
        
        printf("Invalid input!\n");
        return 1;
        
    }
    
    tNum = num;                     /*! move the "num" into "temporary variable" */
    
	/*! Note: This step is optional (Handle negative number) */
    if (tNum < 0) {                 /*! If number negative means */
        
        tNum = abs(tNum);           /*! Convert it into positive using "absolute" keyword -> -246 => 246*/
    }

    int digits = 0;                 /*! Store the Number of digits in this variable */
    
    /*! Let's find-out the number of digits in given number */
    do {
        
        tNum = tNum / 10;           /*! 246 => 24,  24 => 2,    2 => 0*/
        digits ++;                  /*! digits = 1, digits = 2, digits = 3 */
        
    } while (tNum);
    
    
    /*! displays the output on the console window */
    if (num == 0) {
        
        printf("Number of digits = 1\n");
        
    } else {
        
        printf("Number of digits = %d \n", digits);
        
    }
    
    return 0;                   /*! Indicate successful execution */
}