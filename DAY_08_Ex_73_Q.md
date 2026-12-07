Day 8 — Exercise 73: Histogram and Frequency Counting

Concepts: Arrays, frequency counting, indexing, boundary validation and statistical analysis.

1. Objective
Write a C program to count the occurrences of each value in an array, generate a frequency histogram and identify the most frequently occurring value (mode).

2. Input
#define HISTOGRAM_SIZE    (6U)

uint8_t sensor_data[] = {
    1U, 3U, 2U, 3U, 4U,
    2U, 3U, 5U, 1U, 3U
};

uint16_t histogram[HISTOGRAM_SIZE] = {0U};

Valid sensor values range from 0 to 5.

3. Visual representation

    Input sensor data 
    1   3   2   3   4   2   3   5   1   3 
                    |
        Count occurrences of each value 

    Frequency histogram:

                 ^
                 |
    Frequency   4|             4
                3|
                2|      2   2
                1|                  1   1
                0|  0
                  _________________________
                    0   1   2   3   4   5 
                        Sensor Value 

    - Total samples = 10
    - Mode = 3 
    - Maximum frequency = 4 

4. Programming requirements
- Implement the following functions:

uint16_t BuildHistogram(const uint8_t *arr,
                        uint16_t length,
                        uint16_t *histogram,
                        uint16_t histogram_size);

int32_t FindMode(const uint16_t *histogram,
                 uint16_t histogram_size);

void PrintHistogram(const uint16_t *histogram,
                    uint16_t histogram_size);

Function	            Purpose
BuildHistogram()	    Count occurrences and return the number of valid samples
FindMode()	            Return the most frequently occurring value
PrintHistogram()	    Display frequency counts and bars using *

Conditions:
- Reset histogram counters before counting.
- Ignore sensor values outside the histogram range.
- Validate NULL pointers and zero histogram size.
- Return -1 from FindMode() if no valid samples exist.
- If multiple values have the same maximum frequency, return the smallest value.
- Do not use sorting or dynamic memory allocation.

5. Expected output

Sensor Data:
1 3 2 3 4 2 3 5 1 3

Frequency Histogram:
Value 0 : 0
Value 1 : 2 **
Value 2 : 2 **
Value 3 : 4 ****
Value 4 : 1 *
Value 5 : 1 *

Total Samples   : 10
Valid Samples   : 10
Invalid Samples : 0

Mode Value      : 3
Mode Frequency  : 4

6. Hints
- Initialize histogram counters:
for (uint16_t i = 0U; i < histogram_size; i++)
{
    histogram[i] = 0U;
}

- Count valid samples:
if (arr[i] < histogram_size)
{
    histogram[arr[i]]++;
    valid_count++;
}

-Find the maximum frequency:
if (histogram[i] > max_frequency)
{
    max_frequency = histogram[i];
    mode = (int32_t)i;
}

-Print frequency bars:
for (uint16_t j = 0U; j < histogram[i]; j++)
{
    printf("*");
}

7. Boundary test cases
Input samples	    Expected mode	    Maximum frequency
1, 2, 2, 3	            2	                2
3, 3, 3, 3	            3	                4
1, 1, 2, 2	            1	                2
0, 0, 5	                0	                2
2, 2, 8	                2	                2
7, 8, 9	                -1	                0
Empty array	            -1	                0

8. Key concepts

- Parameter	                            Description
Frequency	                            Number of occurrences
Histogram	                            Distribution of frequencies
Mode	                                Most frequently occurring value
Histogram construction	                O(n + k)
Mode identification	                    O(k)
Histogram storage	                    O(k)
Auxiliary space beyond histogram	    O(1)

Here, n is the number of samples and k is the histogram size.

Practical embedded applications: 
    ADC statistical analysis, fault-code frequency counting, sensor diagnostics, communication error monitoring and signal processing.

Remember: 
    The sensor value acts as the histogram array index, and the corresponding array element stores its frequency.

Your task: 
    Write the complete C program implementing all three histogram functions.
