#include <stdio.h>

// Function declaration..
int add(int n1, int n2);
int sub(int n1, int n2);
int (*operation) (int n1, int n2);

int main(void) {
    
    int num1, num2;
    
    // Prompt data from user..
    printf("Input num1 and num2: \n");
    if(scanf("%d %d", &num1, &num2) != 2) {         // Input validation -> Check the two inputs are integers are not
        printf("Invalid inputs!\n");
        return -1;
    }
    
    // Compute addition operation using function pointer..
    operation = &add;                                // Assign the address of add() to the operation -> Funciton pointer
    printf("\nAddress of add()    : %p\n", &add);
    printf("Value of Operation(): %p\n", operation);
    int sum = operation(num1, num2);                // Pass the arguments
    
    operation = &sub;                                // Assign the address of sub() to the function pointer.
    int diff = operation(num1, num2);
    
    // Display output value on the console window..
    printf("\nSum: %d\n", sum);
    printf("Difference: %d\n", diff);
    
    
    return 0;               // Indicate successful execution..
}

// Function definition
int add(int n1, int n2) {
    
    return (n1 + n2);
}

int sub(int n1, int n2) {
    
    return (n1 - n2);
}
