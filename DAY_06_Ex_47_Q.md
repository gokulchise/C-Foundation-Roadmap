Exercise 47 — Array Minimum and Maximum

Concepts: Arrays, loops, pointers and comparison operators.

1. Objective
Write a C program to find the minimum and maximum values in an array of ADC sensor readings, including their index positions.

2. Input
uint16_t adc_samples[] = {
    1200, 850, 2300, 4095, 1500, 300, 2048, 1800
};

3. Programming requirements
Implement the following four functions:

uint16_t FindMinimum(const uint16_t *arr, uint16_t size);

uint16_t FindMaximum(const uint16_t *arr, uint16_t size);

uint16_t FindMinimumIndex(const uint16_t *arr, uint16_t size);

uint16_t FindMaximumIndex(const uint16_t *arr, uint16_t size);

Conditions:
- Use loops and comparison operators.
- Do not sort or modify the original array.
- Do not use global variables.
- Assume a valid pointer and non-empty array.
- For duplicate minimum or maximum values, return the first occurrence.

4. Expected output

Total Samples  : 8

Minimum Value  : 300
Minimum Index  : 5

Maximum Value  : 4095
Maximum Index  : 3

5. Boundary test cases

Input array	    Minimum	    Maximum	    Min index	    Max index
10, 20, 30	    10	        30	        0	            2
30, 20, 10	    10	        30	        2	            0
50, 50, 50	    50	        50	        0	            0
100	            100	        100	        0	            0
0, 4095	        0	        4095	    0	            1
10, 30, 10, 30	10	        30	        0	            1

6. Hints
- Initialize the minimum and maximum values using the first array element.
uint16_t min = arr[0];
uint16_t max = arr[0];

- Calculate the array size in main():
uint16_t size = sizeof(adc_samples) /
                sizeof(adc_samples[0]);
                
Practical application: 
    ADC sensor monitoring, battery voltage monitoring, motor current analysis and temperature monitoring.

Your task: 
    Write the complete C program implementing all four functions.
