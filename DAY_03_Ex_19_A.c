#include <stdio.h>

// Function declaration..
int add(int n1, int n2);
int diff(int n1, int n2);
int calculate(int n1, int n2, int (*operation) (int n1, int n2));


int main(void) {
    
    int num1, num2;         // Declare integer variables..
    
    // Prompt user to input a data..
    printf("Input num1 and num2: \n");
    if(scanf("%d %d", &num1 , &num2) != 2) {
        
        printf("Invalid inputs!\n");
        return 1;
    }
    
    // Execute addition operation using function pointer..
    int sum = calculate(num1, num2, &add);
    int minus = calculate(num1, num2, &diff);
    
    // Display the output on the console window..
    printf("\nSum: %d\n", sum);
    printf("Difference: %d\n", minus);
    
    
    return 0;               // Indicate successful exeuction (or) programe completes successfully..
}

// Function definition..
int add(int n1, int n2) {
    return (n1 + n2);
}

int diff(int n1, int n2) {
    return (n1 - n2);
}

int calculate(int n1, int n2, int (*operation) (int n1, int n2)) {
    
    return (operation(n1, n2));                     // Call the function using function pointer..
}