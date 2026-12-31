Day 2 - Exercise 3: Use logical operators 

Task: 
    Write a C program that reads a temperature and a voltage, then determines whether both are within the 
specified operating limits.

Requirements:
    - Temperature must be between "10 C" and "50 C", inclusive.
    - Voltage must be between "3.0 V" and "3.6 V", inclusive. 
    - Print "System operating normally" if both vlaues are within range.
    - Otherwise, print "Warning: Operating limit exceeded".
    
Example 1:
    Enter temperature: 35 
    Enter voltage: 3.3 
    System operating normally 
    
Example 2:
    Enter temperature: 55 
    Enter voltage: 3.3 
    Warning: Operating limit exceeded 
    
Hints:
    1. Use "float" for voltage and "int" for temperature. 
    2. Use "&&" to combine the two range checks.
    3. Use ">=" and "<=" because the limits are inclusive.
    4. Validate both inputs using "scanf()".
    
The core condition should check that the temperature is within range and the voltage is within range. 