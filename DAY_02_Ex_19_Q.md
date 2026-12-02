Day 2 - Exercise 19: Count sensor threshold crossings 

Task: Count every reading above 30 C.

Given:
    int temperature[6] = { 22, 35, 28, 34, 31, 29 };
    
Write a complete program that:
    1. Uses a "for" loop to inspect all six readings. 
    2. Increments "highCount" whenever a reading is greater than "30".
    3. Prints the total number of readings above 30 C.
    4. Does not use "break", because every reading must be checked. 