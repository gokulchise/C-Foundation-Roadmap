Exercise 127: Object-Like Macros and Expansion

Concepts: #define, symbolic constants, macro expansion and compile-time configuration.


1. Objective
Write a C program to convert ADC raw values into millivolts using object-like macros instead of hard-coded numerical constants.

2. Input
- Define the following configuration macros:
#define ADC_RESOLUTION_BITS  12U
#define ADC_MAX_VALUE        ((1UL << ADC_RESOLUTION_BITS) - 1UL)
#define ADC_REFERENCE_MV     3300U
#define ADC_SAMPLE_COUNT     6U
#define VOLTAGE_THRESHOLD_MV 2500U


- ADC input samples:
uint16_t samples[ADC_SAMPLE_COUNT] = {
    0U, 1024U, 2048U, 3072U, 4095U, 5000U
};


3. Programming requirements
- Define the following status codes:
typedef enum
{
    ADC_SUCCESS,
    ADC_INVALID_INPUT,
    ADC_NULL_POINTER

} ADC_Status_t;


- Implement the following functions:
void ADC_PrintConfiguration(void);

ADC_Status_t ADC_ConvertToMillivolts(
    uint16_t raw, uint32_t *millivolts);

bool ADC_IsThresholdReached(
    uint32_t millivolts);


Conditions:
- Use object-like macros for configuration constants.
- Derive the maximum ADC value from the resolution macro.
- Reject ADC values greater than ADC_MAX_VALUE.
- Validate the output pointer.
- Use integer arithmetic with rounding to the nearest millivolt.
- Preserve the output value when conversion fails.
- Report HIGH when voltage reaches or exceeds the threshold.
- Inspect macro expansion using the GCC preprocessor.
- Do not use floating-point arithmetic or dynamic memory allocation.

4. Macro expansion concept

                            Macro definition
                            #define ADC_RESOLUTION_BITS     12U 
                                    |
                            Preprocessor substitution 

                            Macro usage
                            ((1UL << ADC_RESOLUTION_BITS) - 1UL)
                                    |
                            Expanded expression 
                            ((1UL << 12U) - 1UL)
                                    |
                            Compiler evaluated constant expression 
                                4095 [ Maximum 12-bit ADC Value ]

5. Expected output
--- Object-Like Macros and Expansion ---

--- ADC Configuration ---

ADC Resolution    : 12 bits
ADC Maximum Value : 4095
Reference Voltage : 3300 mV
Voltage Threshold : 2500 mV
Sample Count      : 6

--- ADC Conversion ---

Raw ADC    Voltage      Status
------------------------------------
0          0 mV         NORMAL
1024       825 mV       NORMAL
2048       1650 mV      NORMAL
3072       2476 mV      NORMAL
4095       3300 mV      HIGH
5000       --           INVALID_INPUT

--- Verification ---

Zero Input Test          : PASSED
Maximum Input Test       : PASSED
Rounding Test            : PASSED
Invalid Input Test       : PASSED
NULL Pointer Test        : PASSED
Threshold Boundary Test  : PASSED
Output Preservation Test : PASSED

Macro Expansion Status: COMPLETED


6. Test cases
Input	                Expected result
Raw ADC = 0	            0 mV
Raw ADC = 1024	        825 mV
Raw ADC = 2048	        1650 mV
Raw ADC = 3072	        2476 mV
Raw ADC = 4095	        3300 mV
Raw ADC = 4096	        INVALID_INPUT
Raw ADC = 65535	        INVALID_INPUT
Voltage = 2499 mV	    NORMAL
Voltage = 2500 mV	    HIGH
NULL output pointer	    NULL_POINTER

7. Hints
- ADC conversion formula:
    VmV = ADCraw x Vref / ADCmax 

- Integer conversion with rounding:
millivolts =
    ((uint32_t)raw * ADC_REFERENCE_MV +
     ADC_MAX_VALUE / 2U) / ADC_MAX_VALUE;


- Generate preprocessed source code:
gcc -std=c11 -E -P ex127.c -o ex127.i


Inspect "ex127.i" to observe how symbolic macro names are replaced with their corresponding expressions.

- Display macro definitions:
gcc -std=c11 -E -dM ex127.c


- Compile and execute:
gcc -std=c11 -Wall -Wextra -Wpedantic \
    ex127.c -o ex127

./ex127


8. Practical embedded applications
Macro	                        Application
ADC_RESOLUTION_BITS	            ADC peripheral configuration
ADC_MAX_VALUE	                ADC measurement validation
ADC_REFERENCE_MV	            Sensor voltage conversion
ADC_SAMPLE_COUNT	            Sampling buffer configuration
VOLTAGE_THRESHOLD_MV	        Voltage protection logic

Time complexity: 
    O(1) per conversion.
Auxiliary space: 
    O(1).
Total sample processing: 
    O(N).

Implementation assumption: 
    Simulated 12-bit ADC with a 3.3 V reference and a full-scale endpoint conversion model. The specified configuration fits safely within uint32_t arithmetic.

Remember: 
    Object-like macros perform token substitution during preprocessing. They do not allocate storage as variables do, and they do not provide variable-like type checking.
