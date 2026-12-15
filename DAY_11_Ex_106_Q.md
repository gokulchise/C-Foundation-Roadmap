Exercise 106: Safe ADC Scaling and Integer Rounding

Concepts: ADC conversion, integer rounding, overflow protection, fixed-point arithmetic and input validation.

1. Objective
Write a C program to convert a 12-bit ADC raw value into millivolts using integer arithmetic with truncation and rounding to the nearest integer.

Prevent arithmetic overflow and reject invalid ADC values.

2. Input
#define ADC_MAX_VALUE    (4095U)
#define ADC_REF_MV       (3300U)

uint16_t adc_samples[] = {
    0U, 512U, 1024U, 2048U,
    3072U, 4095U, 4096U
};

3. Conversion formula
- Truncated result:
                    Vmv = ADCraw * Vref / ADCmax 

- Rounded result:
                    Vmv = (ADCraw * Vref) + [ADCmax / 2] / ADCmax 

Both formulas use integer division.

                    3300    |                                           *
                            |
    Voltage (mV)    2475    |                               *
                            |
                    1650    |                   *
                            |
                    825     |       *
                            |
                    0       |*
                            |______________________________________________

                            0       1024        2048        3072        4095
                                            ADC raw value 

Ideal endpoint scaling: 12-bit ADC, 3300 mV reference voltage.

4. Programming requirements
- Define the following status codes:
typedef enum
{
    ADC_SUCCESS,
    ADC_INVALID_VALUE,
    ADC_INVALID_REFERENCE,
    ADC_OVERFLOW,
    ADC_NULL_POINTER

} ADC_Status_t;

- Implement the following functions:
ADC_Status_t ADC_ScaleTruncated(
    uint16_t raw,
    uint32_t reference_mv,
    uint32_t *result);

ADC_Status_t ADC_ScaleRounded(
    uint16_t raw,
    uint32_t reference_mv,
    uint32_t *result);

Conditions:
- Validate the output pointer.
- Accept ADC values from 0 to 4095.
- Reject a zero reference voltage.
- Detect multiplication overflow before calculating.
- Detect addition overflow during rounding.
- Preserve the previous output if conversion fails.
- Do not use floating-point or 64-bit intermediate arithmetic.
- Use UINT32_MAX for overflow validation.

5. Expected output
--- Safe ADC Scaling ---

ADC Raw    Truncated(mV)    Rounded(mV)
0          0                0
512        412              413
1024       825              825
2048       1650             1650
3072       2475             2476
4095       3300             3300
4096       INVALID_VALUE

--- Boundary Tests ---

Zero Reference Test      : PASSED
Multiplication Overflow  : PASSED
Rounding Overflow        : PASSED
NULL Pointer Test        : PASSED
Result Preservation Test : PASSED

Safe ADC Scaling Status: COMPLETED

6. Boundary test cases
    ADC         raw	Reference (mV)	    Expected result
    0	        3300	                0 mV
    2048	    3300	                1650 mV
    4095	    3300	                3300 mV
    4096	    3300	                INVALID_VALUE
    1000	    0	                    INVALID_REFERENCE
    4095	    UINT32_MAX	            OVERFLOW
    1	        UINT32_MAX	            Rounding addition overflow
    1000	    3300	                NULL_POINTER if output is NULL

7. Hints
- Check multiplication overflow:
if ((raw != 0U) &&
    (reference_mv > UINT32_MAX / raw))
{
    return ADC_OVERFLOW;
}

- Calculate numerator safely:
uint32_t numerator = (uint32_t)raw * reference_mv;

- Check rounding addition overflow:
uint32_t offset = ADC_MAX_VALUE / 2U;

if (numerator > UINT32_MAX - offset)
{
    return ADC_OVERFLOW;
}

- Calculate rounded result:
*result = (numerator + offset) / ADC_MAX_VALUE;

8. Practical embedded applications
Application	                    Purpose
STM32 ADC	                    Raw ADC-to-voltage conversion
Battery monitoring	            Integer voltage measurement
Current sensing	                Sensor signal scaling
Temperature monitoring	        Fixed-point sensor conversion
Power electronics	            Voltage and current feedback

Time complexity: O(1).
Auxiliary space: O(1).

Implementation assumption: 
    Use ideal 12-bit endpoint scaling with 4095 as the full-scale code. Hardware calibration and ADC measurement errors are outside this exercise. Reject intermediate arithmetic overflow even if the final mathematical result could fit.

Remember: 
    Integer arithmetic avoids floating-point operations, but multiplication and rounding must both be protected against overflow.
