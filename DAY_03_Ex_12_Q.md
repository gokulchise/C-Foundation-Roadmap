Day 3 - Exercise 12: Validate a parameter using defensive programming 

Let's practise defensive programming, which is important in embedded systems. 

Write a function:
    int calculateAverage(const in data[], int length, float *average);

For this exercise, the function should:
    1. Return '0' if "length <= 0" or "average == NULL".
    2. Otherwise, calculate the average and store it through "average".
    3. Return '1' when the calculation succeeds. 

- This introduces a pointer output parameter, so we'll take it slowly. 
- You only need to use "*average" to store the result and "NULL" to check whether the pointer is 
  valid.