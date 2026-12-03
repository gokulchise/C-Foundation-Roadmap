#include <stdio.h>

#define ADD     0 
#define SUB     1 
#define MUL     2 
#define DIV     3

// Function declaration
int add(int n1, int n2);
int subtract(int n1, int n2);
int multiply(int n1, int n2);
int divide(int n1, int n2);

int calculate(int n1, int n2, int (*const operation) (int n1, int n2));

int main(void) {
    
    int (*operation[4]) (int, int);
    int num1, num2;     // Declare integer variables..
    int opMode;
    
    // Prompt data from user..
    printf("Input num1 and num2: \n");
    if(scanf("%d %d", &num1, &num2) != 2) {
        printf("Invalid Inputs!\n");
        return 1;
    }
    
    printf("Input operaton Mode: 1. '+', 2. '-', 3. '*', 4. '/': ");
    if(scanf("%d", &opMode) != 1) {
        printf("Invalid opMode!\n");
        return 2;
    }
    if(opMode <= 0 || opMode > 4) {
        printf("OpMode out-of-range!\n");
        return 3;
    }
    
    opMode -= 1;
    
    operation[ADD] = &add;
    operation[SUB] = &subtract;
    operation[MUL] = &multiply;
    operation[DIV] = &divide;
    
    if(opMode == DIV && num2 == 0) {
        printf("Error, Division by Zero!\n");
        return 4;
    } else {
    
        int result = calculate(num1, num2, operation[opMode]);
        // Display the output on the console window..
        printf("Result: %d\n", result);
    }
    
    return 0;           // Indicate successful exeuciton..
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

int calculate(int n1, int n2, int (*const operation) (int n1, int n2)) {
    return operation(n1, n2);
}
