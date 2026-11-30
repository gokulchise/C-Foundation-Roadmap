#include <stdio.h>

int main(void) {
    
    int num1, num2;                         // Declare two integer variables.
    
    // Ask user to get two numbers.
    printf("Enter two numbers: \n");
    // Read, store and validate the inputs.
    if (scanf("%d %d", &num1, &num2) != 2) {
        
        printf("Invalid inputs!\n");
        return 1;
        
    }
    
    // Check, which one is larger (or) equal to each other?
    if (num1 == num2) {
        
        printf("Both numbers are equal \n");
        
    } else if (num1 > num2) {
        
        printf("%d is larger \n", num1);
        
    } else {
        
        printf("%d is larger \n", num2);
        
    }
    
    return 0;                               // Indicate successful excution (or) programme completes successfully. 
}