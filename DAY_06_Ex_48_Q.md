Day 6 — Exercise 48: Moving Average Filter

Concepts: Arrays, loops, sliding window, integer arithmetic and digital filtering.

1. Objective
Write a C program to implement a moving average filter that smooths ADC sensor readings by calculating the average of consecutive samples.

2. Input
#define WINDOW_SIZE    (3U)

uint16_t adc_samples[] = {
    1000, 1200, 900, 1500, 1100, 1300, 800, 1600
};


Calculate the average of every three consecutive samples.
    Moving average - Sliding window 
    [0]     [1]     [2]     [3]     [4]     [5]     [6]     [7] 
    1000    1200    900     1500    1100    1300    800     1600 
    
    1. 1000 + 1200 + 900 / 3 => 1033 
    2. 1200 + 900 + 1500 / 3 => 1200 
    3. 900 + 1500 + 1100 / 3 => 1166 (same for all).
    
3. Programming requirements
Implement the following function:

void MovingAverageFilter(const uint16_t *input,
                         uint16_t *output,
                         uint16_t size,
                         uint16_t window_size);

Conditions:
- Use arrays, loops and pointers.
- Use uint32_t for accumulating samples.
- Do not use float or double.
- Do not modify the original array.
- Use integer truncation for division.
- Reject zero window size or a window size greater than the input size.
- Assume valid, non-overlapping input and output buffers with sufficient capacity.

4. Expected output

Original ADC Samples:
1000 1200 900 1500 1100 1300 800 1600

Window Size     : 3
Input Samples   : 8
Output Samples  : 6

Filtered ADC Samples:
1033 1200 1166 1300 1066 1233

Each filtered value is plotted at the last sample index of its window.

5. Boundary test cases

Input array	    Window size	    Expected output
10, 20, 30, 40	2	            15, 25, 35
10, 20, 30	    1	            10, 20, 30
10, 20, 30	    3	            20
100, 100, 100	2	            100, 100
10, 20, 30	    0	            Invalid
10, 20, 30	    4	            Invalid

6. Hints
- Output array size (after validating the window size):
    output_size = size - window_size + 1U;

- Moving average calculation:
    output[i] = (uint16_t)(sum / window_size);
    
Use nested loops initially. Later, optimize using a running sum (sliding-window algorithm).

- Practical application: 
    ADC noise reduction, motor current sensing, load-cell measurement, battery voltage monitoring and temperature sensing.

Use nested loops initially. Later, optimize using a running sum (sliding-window algorithm).

Your task: 
    Write the complete C program implementing the moving average filter.

