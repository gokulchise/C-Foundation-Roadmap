Day 3 - Exercise 9: Write a function to find the minimum 

Let's reinforce the same concept before adding anything more advanced.

Use this array:
    int numbers[5] = { 12, 45, 23, 67, 34 };

Write a complete program that defines:
    int findMinimum(int a, int b);

Requirements:
    1. Return the smaller of the two integers. 
    2. If both values are equal, return that value.
    3. Initialize "min" with "numbers[0]".
    4. Use a "for" loop starting at index '1'.
    5. Call "findMinimum(min, numbers[i])" in each iteration. 
    6. Print the final minimum.