Day 8 — Exercise 74: Lookup Table Interpolation

Concepts: Lookup tables (LUT), linear interpolation, integer arithmetic and sensor calibration.

1. Objective
Write a C program to convert an ADC reading into a temperature value using a lookup table and linear interpolation.

Interpolation estimates an unknown value between two known data points.

2. Input

#define LUT_SIZE    (5U)

const uint16_t adc_table[LUT_SIZE] = {
    0U, 250U, 500U, 750U, 1000U
};

const int16_t temp_table[LUT_SIZE] = {
    0, 25, 50, 75, 100
};

uint16_t adc_value = 625U;

ADC value	Temperature (°C)
0	            0
250	            25
500	            50
750	            75
1000	        100

3. Visual representation

                    100 |                               *
    Temperature         |
                    75  |                       *
                        |--------------------+  ADC = 625 (Temp = 62.5 C)
                    50  |               *    |
                        |                    |
                    25  |       *            |
                        |                    |
                    0   | *                  |
                         ------------------------------------>
                          0      250     500     750     1000

        * -> Known LUT values 
        + -> Interpolated value 

4. Programming requirements
- Implement the following function:
int16_t LookupInterpolate(const uint16_t *x_table,
                          const int16_t *y_table,
                          uint16_t length,
                          uint16_t input);

Conditions:
- Find the interval containing the input value.
- Perform linear interpolation using integer arithmetic.
- Use wider intermediate variables to prevent arithmetic overflow.
- Clamp inputs outside the table range to the nearest endpoint.
- Return INT16_MIN for NULL pointers, fewer than two entries or invalid ADC table ordering.
- Require strictly increasing ADC table values.
- Reserve INT16_MIN as an error code; temperature entries must not use this value.
- Do not use floating-point arithmetic or dynamic memory allocation.

5. Interpolation formula

        y = y0 + (x - x0) (y1 - y0) / (x1 - x0)

Variable	                Value
x — Input ADC	            625
x₀ — Lower ADC	            500
x₁ — Upper ADC	            750
y₀ — Lower temperature	    50
y₁ — Upper temperature	    75

        y = 50 + (625 - 500) (75 - 50) / (750 - 500)

        y = 62.5 C 

With integer arithmetic, the result for this input is 62°C.

6. Expected output

ADC Input               : 625
Interpolated Temperature: 62 C

7. Hints
- Find the correct interval:
if ((input >= x_table[i]) &&
    (input <= x_table[i + 1U]))

- Calculate the interpolated value:
int64_t dx = (int64_t)input - x_table[i];
int64_t dy = (int64_t)y_table[i + 1U] - y_table[i];

int64_t range = (int64_t)x_table[i + 1U] -
                x_table[i];

result = y_table[i] + ((dx * dy) / range);

8. Boundary test cases

ADC input	Expected temperature
0	            0°C
125	            12°C
250	            25°C
375	            37°C
500	            50°C
625	            62°C
750	            75°C
875	            87°C
1000	        100°C
1200	        100°C (clamped)

Time complexity: O(n) using linear search.
Auxiliary space: O(1).

Practical embedded applications: 
    NTC thermistor conversion, battery voltage-to-SOC estimation, load cell calibration, pressure sensor calibration and motor speed control.

Remember: 
    A lookup table stores known values, while interpolation estimates values between them.

