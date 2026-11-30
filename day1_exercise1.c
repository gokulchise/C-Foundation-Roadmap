/*
C programming - Day 1: Variables, Data Types, and Basic Input/Output.

Lesson 1: Variables and data types:
    A "variable" is a named object that stores a value your program can use. 

    int temperature = 25;
    float voltage = 3.3f;
    char status = 'A';
    
    Data type       Stores                      Example 
    int             Integer values              25 
    float           Floating-point values       3.3f 
    char            A character                 'A' 
    
    In embedded C, choosing a suitable data type matters because memory and numeric ranges can affect your program's behavior.

Lesson 2: Input and output 
    
    #include <stdio.h>
    
    int main(void) {
        
        int number;
        
        printf("Enter a number: ");
        scanf("%d", &number);
        
        printf("You entered: %d\n", number);
        
        return 0;
    }
    
    Understand these three imporant parts:
        - "printf()", displays information.
        - "scanf()", reads input from the user. 
        - "%d", is the format specifier for an "int".
        - "&number" gives "scanf" the address where it should store the input. 
    
Your first coding exercise:
    
    Day 1. Exercise 1:
    Write a C program to add two integers:
        Your program must:
            1. Declare two integer variables. 
            2. Read two numbers from the user. 
            3. Calculate their sum.
            4. Print the result. 
            
    Example output:
        Enter two numbers: 12 8 
        Sum = 20 

*/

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










