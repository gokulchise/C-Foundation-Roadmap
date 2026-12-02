Day 2 - Exercise 11: Combine "switch-case" with an embedded sensor 

Let's apply "switch-case" to a simple sensor diagnostic program.

The sensor provides a status code:
    
    Status code                 Meaning 
        0                   Sensor OK 
        1                   Sensor disconnected 
        2                   Sensor out of range 
    Any other value         Unknown sensor error 
    
Your task: Write a complete C program that:
    1. Reads an integer "sensorStatus".
    2. Validates the input using "scanf".
    3. Uses "switch-case" to print the appropriate message. 
    4. Uses "break" where required.
    5. Returns '0' when the program completes successfully.