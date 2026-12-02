Day 2 - Exercise 18: Find a sensor threshold crossing 

Let's apply loops and conditions to a practical sensor task. 

You have these readings:
    int temperature[6] = { 22, 25, 28, 34, 31, 29 };
    
Task:
    Write a program that finds the "first temperature greater than 30 C", prints its value, and stops 
    searching using "break".

Requirements:
    1. Use a "for" loop to check the six readings. 
    2. If a temperature is greater than "30", print it. 
    3. Use "break" to stop after the first matching reading. 
    4. If no reading exceeds "30", print "No high temperature found".