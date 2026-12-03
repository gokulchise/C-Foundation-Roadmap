Day 3 - Exercise 20: Function pointers with "switch" and "callbacks".

Let's build a simple calculator using function pointers. 

Requirements:
    1. Implement "add(), subtract(), multiply(), and divide()".
    2. Implement a "calculate()" function that accepts two integers and a function pointer. 
    3. Use "switch" to select the appropriate function. 
    4. Reject division by zero. 
    5. Display the result. 
    
Use this function-pointer type:
    int (*operation) (int, int);
    
For division, use integer division in this exercise:

Test case:
    Operation       Inputs      Expected result 
    Addition        20, 10      30 
    Subtraction     20, 10      10 
    Multiplication  20, 10      200 
    Division        20, 10      2 
    Division        20, 0       Error 