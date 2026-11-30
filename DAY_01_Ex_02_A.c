#include <stdio.h>

int main(void) {
    
    int num1, num2;             // Declare two integer variables.
    
    // Ask user to enter two numbers 
    printf("Enter two integers: \n");
    // Get, store user data with input validation.
    if(scanf("%d %d", &num1, &num2) != 2) {
        printf("Invalid inputs!");
        return 1;
    }
    
    // Declare variables for storing computation values.
    int sum, difference, product;
    
    // Do computation steps here:
    sum = num1 + num2;
    difference = num1 - num2;
    product = num1 * num2;
    
    // Display the results:
    printf("Sum = %d\n", sum);
    printf("Difference = %d\n", difference);
    printf("Product = %d\n", product);
    
    return 0;                   // Indicate successful execution..
}