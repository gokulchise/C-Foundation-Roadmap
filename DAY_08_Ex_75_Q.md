Day 8 — Exercise 75: Saturating Arithmetic

Concepts: Integer overflow, underflow, type casting, boundary checking and arithmetic saturation.

1. Objective
Write a C program to perform addition and subtraction using saturating arithmetic on uint8_t values.

Saturating arithmetic limits the result to the minimum or maximum representable value instead of allowing wraparound.

Valid range: 0 to 255.

2. Input
uint8_t a = 200U;
uint8_t b = 100U;

uint8_t c = 50U;
uint8_t d = 80U;

3. Visual representation

    Normal arithmetic Vs. Saturating arithmetic 

        Unsigned 8-bit result range: 0-255 
        - Normal addition: 200 + 100 = 300          -> 44 Wraparound after conversion 
        - Saturating addition: 200 + 100 = 300      -> 255 Clamped to maximum 
        - Normal subtraction: 50 - 80 = -30         -> 226 Wraparound after conversion
        - Saturating subtractio: 50 - 80 = -30      -> 0 Clamped to minimum 

                255 |--------_____ Maximum 
                    |       /
        Output      |      / 
                    |     /  
                0   |----/ Minimum 
                     -----------------
                        0    255 
                     Arithmetic result 

- Saturation keeps the output within the valid numerical range.

4. Programming requirements
- Implement the following functions:
uint8_t SaturatingAdd(uint8_t a, uint8_t b);
uint8_t SaturatingSub(uint8_t a, uint8_t b);

Function	        Purpose
SaturatingAdd()	    Limit addition result to 255
SaturatingSub()	    Limit subtraction result to 0

Conditions:
- Use "uint16_t" for intermediate addition.
- Use "UINT8_MAX" instead of hardcoding "255".
- Prevent overflow and underflow in the final result.
- Return the normal result when it is within range.
- Do not use floating-point arithmetic.

5. Expected output

Saturating Addition:
200 + 100 = 255

Saturating Subtraction:
50 - 80 = 0

Normal Range Operations:
100 + 50 = 150
100 - 50 = 50

6. Hints
- Saturating addition:
uint16_t result = (uint16_t)a + (uint16_t)b;

Check whether result exceeds UINT8_MAX before converting it to uint8_t.

- Saturating subtraction:
if (a < b)
{
    return 0U;
}

Otherwise, return the subtraction result.

7. Boundary test cases
Operation	        Normal uint8_t result	    Saturated result
100 + 50	        150	                        150
200 + 100	        44	                        255
255 + 1	            0	                        255
255 + 255	        254	                        255
100 − 50	        50	                        50
50 − 80	            226	                        0
0 − 1	            255	                        0
255 − 255	        0	                        0

Time complexity: O(1).
Auxiliary space: O(1).

Practical embedded applications: 
    PWM duty-cycle control, motor speed control, DAC output limiting, digital signal processing, Battery percentage calculations and bounded error counters.

Remember: 
    Normal unsigned wraparound can produce unexpected values, whereas saturating arithmetic clamps the result to the permitted limits.

Your task: 
    Write the complete C program implementing SaturatingAdd() and SaturatingSub().

