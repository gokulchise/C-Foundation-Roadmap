#include <stdio.h>

#define ADD     1 
#define SUB     2 
#define MUL     3 
#define DIV     4 

// Function declaration..
int add(int n1, int n2);
int subtract(int n1, int n2);
int multiply(int n1, int n2);
int divide(int n1, int n2);
int calculate(int n1, int n2, int (*operation) (int n1, int n2));

int main(void) {
    
    int num1, num2;
    int opMode;
    
    // Prompt data from user..
    printf("Enter operation (1. '+', 2. '-', 3. '*', 4. '/'): ");
    if(scanf("%d", &opMode) != 1) {
        printf("Invalid operation mode!\n");
        return 1;
    }
    if(opMode <= 0 || opMode > 4) {
        printf("Invalid operation mode!\n");
        return 2;
    }
    
    printf("Input num1 and num2: \n");
    if(scanf("%d %d", &num1, &num2) != 2) {
        printf("Invalid inputs!\n");
        return 3;
    }
    
    // To select appropriate function..
    switch(opMode) {
        
        case ADD:
            printf("Sum : %d\n", calculate(num1, num2, &add));
        break;
        
        case SUB:
            printf("Diff: %d\n", calculate(num1, num2, &subtract));
        break;
        
        case MUL:
            printf("Mul: %d\n", calculate(num1, num2, &multiply));
        break;
        
        case DIV:
            if (num2 == 0) {
                printf("Error: Division by zero!\n");
            } else {
                printf("Div: %d\n", calculate(num1, num2, divide));
            }
        break;
        
        default:
            printf("Invalid operation!\n");
            break;
    }


    return 0;                   // Indicate successful execution..
}

// Function definition..
int add(int n1, int n2) {
    return (n1 + n2);
}

int subtract(int n1, int n2) {
    return (n1 - n2);
}

int multiply(int n1, int n2) {
    return (n1 * n2);
}

int divide(int n1, int n2) {
    return (n1 / n2);
}

int calculate(int n1, int n2, int (*operation) (int n1, int n2)) {
    
    return (operation(n1, n2));
}