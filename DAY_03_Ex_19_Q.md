Day 3 - Exercise 19: Function pointer as a callback.

Let's apply this concept to a small embedded-style operation selector. 

Write a function with this declaration:
    int calculate(int a, int b, int (*operation)(int, int));
    
Requirements:
    1. Implement "add() and sub()".
    2. Implement "calculate()" so it calls the supplied function pointer and returns the result. 
    3. In "main()", call "calculate(20, 10, add)" and "calculate(20, 10, sub)".
    4. Print both results.
    
Expected output:
    Addition    : 30 
    Subtraction : 10 
    
Key difference from Exercise 18: Instead of assigning the pointer inside "main()" and calling it 
directly, you will pass the function itself to another function. 