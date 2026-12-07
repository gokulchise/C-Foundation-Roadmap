Day 8 — Exercise 76: Integer Fixed-Point Low-Pass Filter

Concepts: Digital filtering, fixed-point arithmetic, sensor noise reduction and integer operations.

1. Objective
Write a C program to smooth fluctuating sensor readings using a first-order digital low-pass filter without floating-point arithmetic.

2. Input
#define FIXED_POINT_SCALE    (256L)
#define FILTER_DIVISOR       (4L)

uint16_t sensor_data[] = {
    100U, 100U, 180U, 180U, 180U, 100U
};

Initialize the filter state using the first sensor reading.

3. Filter formula

        y[n] = y[n-1] + α(x[n] - y[n-1])

Parameter	    Description
x[n]	        Current sensor reading
y[n]	        Current filtered output
y[n-1]	        Previous filtered output
α	            Smoothing factor (0.25)

Use a fixed-point scale of 256 to preserve fractional precision without using float or double.

4. Visual representation

    200 |
        |
    180 |                   *       *       *
        |
    160 |
        |                                   +
    140 |
        |                           +               +
    120 |                   +
        |
    100 |   +*      +*                              *
        |
    80  |
        |______________________________________________
            1       2       3       4       5       6

-> '+' = Filtered signal 
-> '*' = Raw Sensor Readings
The filtered signal changes gradually instead of following sudden input changes immediately. Labels show integer outputs.

5. Programming requirements
- Implement the following function:
uint16_t LowPassFilter(uint16_t input,
                       int32_t *filter_state);

Conditions:
- Use fixed-point arithmetic with eight fractional bits (scale 256).
- Set the smoothing factor to 1/4 (0.25).           [ 1 - No smoothing, 0.5 - Light smoothing, 0.25 - Medium smoothing, 0.125 - Strong smoothing, 0.0625 - Very strong smoothing]
- Preserve the previous filtered state between function calls.
- Use signed int32_t arithmetic to handle increasing and decreasing inputs.
- Validate the NULL pointer and return the unfiltered input if it is NULL.
- Do not use floating-point arithmetic or dynamic memory allocation.

6. Expected output

Sample    Raw Input    Filtered Output
--------------------------------------
1         100          100
2         100          100
3         180          120
4         180          135
5         180          146
6         100          134

Filtering Status: COMPLETED

7. Hints
- Initialize the filter state:
int32_t filter_state =
    (int32_t)sensor_data[0] * FIXED_POINT_SCALE;

- Convert input into fixed-point format:
int32_t input_scaled =
    (int32_t)input * FIXED_POINT_SCALE;

- Update the filter state:
*filter_state +=
    (input_scaled - *filter_state) / FILTER_DIVISOR;

- Convert back to integer format:
return (uint16_t)(*filter_state / FIXED_POINT_SCALE);

8. Test cases
Previous output	    Current input	    Expected output
100	                100	                100
100	                180	                120
120	                180	                135
100	                0	                75
0	                100	                25
0	                65535	            16383

Each test assumes the previous filter state represents the listed value exactly.

Time complexity: O(1) per sample.
Auxiliary space: O(1).

Practical embedded applications: 
    ADC filtering, load cell measurements, motor current sensing, temperature monitoring and battery voltage smoothing.

Remember: 
    A low-pass filter reduces rapid signal variations, while fixed-point arithmetic preserves fractional precision without floating-point operations.

Your task: 
    Write the complete C program implementing LowPassFilter().