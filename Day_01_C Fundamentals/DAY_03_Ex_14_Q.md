Day 3 - Exercise 14: Convert ADC count to voltage 

Let's connect functions to a practical embedded-firmware calculation. 

Assume a 12-bit ADC with a reference voltage of 3300 mV.
    - ADC count range: 0 to 4095. 
    - Reference voltage: 3300 mV 
    
The conversion formula is :
    VmV = ADC count * 3300 / 4095;
    
Task: Write a function with this prototype:
    float adcToMillivolts(unsigned int adcCount);
    
Requirements:
    1. Define "ADC_MAX_COUNT" as "4095U".
    2. Define "ADC_REFERENCE_MV" as "3300.0f".
    3. Convert the ADC count into millivolts and return the result. 
    4. In "main()", test ADC counts "0, 2048, and 4095".
    5. Print each voltage to two decimal places. 
    
Hint: Use floating-point arithmetic to avoid unintended integer truncation. 

Expected results:
    ADC count               Expected voltage 
    0                       0.00 mV 
    2048                    1650.40 mV 
    4095                    3300.00 mV 