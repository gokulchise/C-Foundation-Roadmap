Day 3 - Exercise 18: Function pointers. 

Let's move to a core C concept used in embedded drivers, callback, and event handling. 

First, consider this ordinary function:

    int add(int a, int b) {
        
        return a + b;
        
    }
    
A function pointer can store the address of a compatible function, allowing you to call that function indirectly.

Task: Write a program that:
    1. Defines "add(int a, int b)" and "subtract(int a, int b)".
    2. Declares a function pointer compatible with both functions. 
    3. Assigns the pointer to "add", calls it with "20" and "10", andn prints the result. 
    4. Reassigns the pointer to "subtract", calls it with the same values, and prints the results. 
    
Hint for the function-pointer declaration:
    int (*operation) (int , int );
    
Expected output:
    Addition: 30 
    Subtraction: 10 