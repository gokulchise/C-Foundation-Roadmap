Day 6 — Exercise 49: Array Reversal

Concepts: Arrays, pointers, loops, swapping and in-place memory operations.

1. Objective
Write a C program to reverse the elements of an array without using an additional array.

2. Input
uint16_t data[] = {10, 20, 30, 40, 50, 60};

- Array reversal - Step-by-step 
    [0]     [1]     [2]     [3]     [4]     [5] 
    10      20      30      40      50      60 
    Left                                    Right 
    
    1. Swap 10 and 60 
    2. Swap 20 and 50 
    3. Swap 30 and 40 
    
3. Programming requirements
- Implement the following two functions:
void ReverseArray(uint16_t *arr, uint16_t size);

void PrintArray(const uint16_t *arr, uint16_t size);

Function	        Purpose
ReverseArray()	    Reverse the original array
PrintArray()	    Display array elements

Conditions:
- Use a loop and a temporary variable.
- Do not use an additional array.
- Support both odd and even array sizes.
- Handle empty arrays and single-element arrays safely.
- Perform the reversal in-place.

4. Expected output

Total Elements : 6

Original Array:
10 20 30 40 50 60

Reversed Array:
60 50 40 30 20 10

5. Boundary test cases

Input	                Expected output
10, 20, 30, 40	        40, 30, 20, 10
10, 20, 30, 40, 50	    50, 40, 30, 20, 10
10, 20	                20, 10
100	                    100
10, 10, 10	            10, 10, 10
Empty array	            No operation

6. Hints
- Initialize two index variables after checking that the size is greater than one:
uint16_t left  = 0U;
uint16_t right = size - 1U;

- Swap the elements:
temp = arr[left];
arr[left] = arr[right];
arr[right] = temp;

- Move the indices towards the centre after each swap.
left++;
right--;

Target complexity: 
    O(n) time and O(1) auxiliary space.

Practical application: 
    Communication buffer manipulation, byte-order conversion and reversing stored sensor samples.

Your task: 
    Write the complete C program implementing both functions.
