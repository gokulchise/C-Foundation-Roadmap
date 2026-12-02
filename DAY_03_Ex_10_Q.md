Day 3 - Exercise 10: Build a reusable sensor-analysis function. 

Let's combine your function knowledge with the array processing.

Task: 
    Write a program that calculates the sum of an array using a reusable function. 

Given:
    int readings[5] = { 10, 20, 30, 40, 50 };

Define this function:
    int calculateSum(const int data[], int length);

Requirements:
    1. The function accepts an integer array and its length. 
    2. It initializes a local accumulator to '0'.
    3. It uses a "for" loop to add every element. 
    4. It returns the total "sum".
    5. "main()" calls the function and prints the returned value. 

New concept: "const int data[]" indicates that the function should not modify the array elements
through this pointer. 