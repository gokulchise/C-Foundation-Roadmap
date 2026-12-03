Day 3 - Exercise 21: Function pointer array.

Let's improve your calculator by removing the "switch" statement. 

Task: Use an array of function pointers. 

Function-pointer array declaration:
    int (*operations[4])(int, int);
    
Requirements:
    1. Store the addresses of "add, subtract, multiply, and divide" in the array. 
    2. Use the user's operation selection to access the corresponding function. 
    3. Execute the function through the array. 
    4. Validate the operation index. 
    5. Handle division by zero. 
    
Hint: Your operation choices are "1, 2, 3, and 4", but array indices start at '0'.

Expected mapping: 
    User selection      Array index     Function 
        1                   0           add 
        2                   1           subtract 
        3                   2           multiply 
        4                   3           divide 
        
Write the program without using "switch".