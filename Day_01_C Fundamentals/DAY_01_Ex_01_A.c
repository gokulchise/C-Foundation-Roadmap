#include <stdio.h>

int main(void) {
    
    int num1, num2;                                     // 1. Declare two integer variables.
    
    // Ask the user to enter two numbers:
    printf("Enter two integers: \n");
    if(scanf("%d %d", &num1, &num2) != 2) {             // 2. Read two numbers from the user with input validation.
        printf("Invalid inputs!\n");                    // Checks, whether the input successfully read two integers. 
        return 1;
    }
    
    int sum = num1 + num2;                              // 3. Calculate their sum.
    
    printf("Sum = %d\n",sum);                           // 4. Print the result.
    
    return 0;                                           // Indicate successful exeuction..
}










