Day 5 — Exercise 45: ADC Conversion and Fixed-point Scaling

Concepts: ADC, bit masking, integer arithmetic, fixed-point calculation and typecasting.

1. Objective
Write a C program to extract a 12-bit ADC value and convert it into voltage (mV) and percentage without using floating-point arithmetic.

2. Input
#define ADC_RESOLUTION    (12U)
#define ADC_MAX_VALUE     (4095U)
#define ADC_REF_MV        (3300U)
#define ADC_MASK          (0x0FFFU)

uint16_t adc_register = 0xA800U;

Assume the lower 12 bits contain ADC data and the upper four bits contain status information.

- 16-bit ADC register - 0xA800 
    
    Status bits     |        12-bit ADC data 
    B15 B14 B13 B12 |   B11     B10     B9      B8      B7      B6      B5      B4      B3      B2      B1      B0 
    1   0   1   0   |   1       0       0       0       0       0       0       0       0       0       0       0
        0xA                                     0x800 = 2048 
                    |
                Apply mask: 0x0FFF 
                    | 
                0x0800 = 2048 (Extracted ADC value)
                
3. Programming requirements
Implement the following five functions:

uint16_t ExtractADCValue(uint16_t adc_register);

uint16_t ADCToMillivolts(uint16_t adc_value);

uint8_t ADCToPercentage(uint16_t adc_value);

uint16_t ADCToPercentageX100(uint16_t adc_value);

uint8_t IsValidADCValue(uint16_t adc_value);

Function	            Purpose
ExtractADCValue()	    Extract lower 12 bits
ADCToMillivolts()	    Convert ADC value to millivolts
ADCToPercentage()	    Convert ADC value to 0–100%
ADCToPercentageX100()	Calculate percentage with two decimal places
IsValidADCValue()	    Check whether ADC value is within 0–4095

Conditions:
- Do not use float or double.
- Use uint32_t for intermediate multiplication to prevent overflow.
- Use integer truncation for division.
- Validate ADC values before conversion.

4. Expected output

ADC Register        : 0xA800
Extracted ADC Value : 2048
ADC Value Valid     : YES

Voltage             : 1650 mV
Percentage          : 50%
Precise Percentage  : 50.01%

5. Boundary test cases

ADC value	Voltage (mV)	Percentage	Precise percentage
0	            0	            0%	        0.00%
1024	        825	            25%	        25.00%
2048	        1650	        50%	        50.01%
3072	        2475	        75%	        75.01%
4095	        3300	        100%	    100.00%
4096	        Invalid	        Invalid	    Invalid

6. Hints
ADC extraction:
    adc_value = adc_register & ADC_MASK;
    
- Voltage conversion:
    VmV = ADC value * 3300 / 4095 
    
- Percentage conversion:
    Percentage = ADC value * 100 / 4095 
    
- Fixed-point percentage:
    Percentage(x100) = ADC value * 10000 / 4095 
    
For example, a fixed-point result of "5001" represents "50.01%"".


- Practical application: 
    Battery voltage monitoring, motor current sensing, temperature measurement and sensor signal processing.

Task: 
    Write the complete C program implementing all five functions.
