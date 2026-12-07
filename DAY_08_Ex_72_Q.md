Day 8 — Exercise 72: Median of Three Samples

Concepts: Conditional statements, comparison, median filtering and sensor noise reduction.

1. Objective
Write a C program to find the median of three sensor readings without using arrays or sorting algorithms.

The median is the middle value when the numbers are arranged in ascending order. It helps reject isolated abnormal sensor readings.

2. Input
uint16_t sample1 = 250U;
uint16_t sample2 = 950U;
uint16_t sample3 = 260U;

3. Visual representation

    Received sensor samples 
        Sample 1        Sample 2 (Spike)       Sample 3 
        250             950                     260
                            |
                        Median = 260 
                            |   Arrange values conceptutally 
        250                 260                 950 
        Minimum             Median              Maximum 

    -> Arithmetic mean = 486.67 (Affected by the spike) 
    -> Median value = 260 (Rejects the isolated spike) 

4. Programming requirements
- Implement the following function:
uint16_t MedianOfThree(uint16_t a,
                       uint16_t b,
                       uint16_t c);

Conditions:
- Use if-else statements and logical operators.
- Return the middle value.
- Handle duplicate and identical values.
- Do not use arrays, loops or sorting functions.
- Avoid arithmetic overflow.

5. Expected output

Sample 1     : 250
Sample 2     : 950
Sample 3     : 260

Median Value : 260

6. Hints
- Check whether a is the median:
if (((a >= b) && (a <= c)) ||
    ((a >= c) && (a <= b)))
{
    return a;
}

Similarly, check whether b is the median. If neither a nor b satisfies the condition, return c.

7. Boundary test cases
Sample A	Sample B	Sample C	Median
250	        950	        260	        260
10	        20	        30	        20
30	        20	        10	        20
20	        30	        10	        20
10	        10	        20	        10
10	        20	        20	        20
50	        50	        50	        50
0	        65535	    100	        100

8. Key concepts
Parameter	            Description
Number of samples	    3
Time complexity	        O(1)
Auxiliary space	        O(1)
Dynamic allocation	    Not required
Noise rejection	        Isolated high or low spikes

Practical embedded applications: 
    ADC noise filtering, temperature sensors, pressure sensors, load cells and motor current measurements.

Remember: 
    The mean calculates the average, whereas the median selects the middle value. Median filtering is particularly useful for rejecting impulse noise.

9. Mean vs. Median
Parameter	                    Mean	                Median
Method	                        Arithmetic average	    Middle value
Input samples	                250, 950, 260	        250, 950, 260
Result	                        486.67	                260
Sensitivity to outliers	        High	                Low
Impulse noise rejection	        Limited	                Good
Arithmetic overflow risk	    Possible	            None with comparison-based implementation

Your task: 
    Write the complete C program implementing MedianOfThree().
