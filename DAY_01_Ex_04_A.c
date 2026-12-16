#include <stdio.h>

#define METHOD_1 (1)

int main(void) {
    
    int num;                            // Declare a integer varible.
    
    // Ask user to enter a number:
    printf("Enter an integer: ");
    // Read, store the input with input validation.
    if( scanf("%d", &num) != 1 ) {
        
        printf("Invalid input!\n");
        return 1;
        
    }
    
    // Check, whether a input even or odd.
#if METHOD_1
        
    printf("Method: doing modulus operation \n");
    if (num % 2 == 0) {
        
        printf("%d is even.\n", num);
        
    } else {
        
        printf("%d is odd. \n", num);
        
    }

#else 

    printf("Method: doing bitWise checking \n");
    if (num & 0x01) {
        
        printf("%d is odd.\n", num);
        
    } else {
        
        printf("%d is even.\n", num);
        
    }

#endif
    
    return 0;                           // Indicate successful exeuction (or) programme completes successfully..
}
