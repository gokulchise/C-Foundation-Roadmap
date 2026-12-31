Day 1 - Exercise 10: Count the digits in an integer 

Task: 
    Write a C program that reads an integer and counts how many digits it contains.
    
Examples:
    Input           Expected output 
    5832            Number of digits = 4 
    7               Number of digits = 1 
    0               Number of digits = 1 
    -246            Number of digits = 3 
    
For "negative numbers", do not count the minus sign as a digit. 

Hints:
    - Read and validate the integer. 
    - Handle zero as a special case.
    - Repeatedly divide the number by "10" and count how many divisions are needed until it becomes zero. 
    - Remember that integer division removes the last digit: "5832 / 10" becomes "583".