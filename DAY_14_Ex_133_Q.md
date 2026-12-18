Exercise 133: Stringification and Token Pasting

Concepts: Stringification (#), token pasting (##), macro expansion and identifier generation.


1. Objective
Write a C program to generate variable names, function names and diagnostic messages using the stringification and token-pasting operators.

2. Input
#define FIRMWARE_VERSION 105
#define CHANNEL_ID       2
#define ADC_RESOLUTION   12

uint32_t sensor_1 = 250U;
uint32_t sensor_2 = 350U;
uint32_t sensor_3 = 450U;


3. Programming requirements
- Implement the following macros:
STRINGIFY_RAW(x)
STRINGIFY(x)

CONCAT_RAW(a, b)
CONCAT(a, b)

SENSOR_VALUE(id)
DECLARE_SENSOR(id, value)

PRINT_VARIABLE(var)
DEFINE_SENSOR_READER(id)


- Implement the following functions:
void Macro_TestStringification(void);

void Macro_TestTokenPasting(void);

void Macro_TestGeneratedFunctions(void);


Conditions:
- Use # to convert macro arguments into string literals.
- Use ## to concatenate tokens into valid identifiers.
- Implement two-level macro expansion.
- Generate sensor_4 using DECLARE_SENSOR(4, 550U).
- Generate functions named Sensor_Read_1(), Sensor_Read_2() and Sensor_Read_3() using macros.
- Display variable names and corresponding values.
- Verify results using assertions and strcmp().
- Do not use dynamic memory allocation.

4. Stringification and token pasting

    - stringification (#) 
        STRINGIFY_RAW(sensor_1)
                |
            #sensor_1 
                |
            "sensor_1" 
    Produces a string literal 

    - Token pasting (##) 
        CONCAT_RAW(sensor_, 1) 
                |
            sensor_ ## 1 
                |
            sensor_1 
    Produces an identifier 

5. Expected output
--- Stringification and Token Pasting ---

--- Stringification ---

Raw Firmware Macro : FIRMWARE_VERSION
Expanded Firmware  : 105
ADC Resolution     : 12
Variable Name      : sensor_1

--- Token Pasting ---

sensor_1 = 250
sensor_2 = 350
sensor_3 = 450
sensor_4 = 550

Selected Channel   : 350

--- Generated Functions ---

Sensor_Read_1() : 250
Sensor_Read_2() : 350
Sensor_Read_3() : 450

--- Verification ---

Stringification Test      : PASSED
Macro Expansion Test      : PASSED
Token Pasting Test        : PASSED
Variable Generation Test  : PASSED
Function Generation Test  : PASSED
Channel Selection Test    : PASSED

Macro Generation Status: COMPLETED


6. Test cases
Macro expression	                    Expected result
STRINGIFY_RAW(sensor_1)	                "sensor_1"
STRINGIFY_RAW(FIRMWARE_VERSION)	        "FIRMWARE_VERSION"
STRINGIFY(FIRMWARE_VERSION)	            "105"
STRINGIFY(ADC_RESOLUTION)	            "12"
CONCAT(sensor_, 2)	                    sensor_2
CONCAT(sensor_, CHANNEL_ID)	            sensor_2
SENSOR_VALUE(3)	                        450
SENSOR_VALUE(CHANNEL_ID)	            350
DECLARE_SENSOR(4, 550U)	                Creates sensor_4
Sensor_Read_3()	                        450

7. Hints
- Two-level stringification:
#define STRINGIFY_RAW(x) #x

#define STRINGIFY(x) STRINGIFY_RAW(x)


- Two-level token pasting:
#define CONCAT_RAW(a, b) a##b

#define CONCAT(a, b) CONCAT_RAW(a, b)


- Generate variable identifiers:
#define SENSOR_VALUE(id) CONCAT(sensor_, id)


- Generate function identifiers:
CONCAT(Sensor_Read_, 1)


Use this expression within the generated function definition.

- Inspect macro expansion:
gcc -std=c11 -E -P ex133.c -o ex133.i


- Compile and execute:
gcc -std=c11 -Wall -Wextra -Wpedantic \
    -Wconversion -Werror ex133.c -o ex133

./ex133


8. Practical embedded applications
Application	                Macro usage
GPIO drivers	            Generate pin identifiers
UART drivers	            Generate channel-specific functions
ADC drivers	                Generate sensor identifiers
Diagnostic logging	        Convert variable names into strings
Firmware configuration	    Display build-time constants
Peripheral drivers	        Reduce repetitive declarations

Time complexity: 
    O(1) per generated sensor read.
Auxiliary space: 
    O(1) per sensor read.

Implementation assumption: 
    Sensor identifiers are compile-time tokens, not runtime variable values. Generated identifiers must be valid C tokens.

Remember: 
    # converts tokens into strings, while ## combines tokens. Two-level macros allow arguments to expand before stringification or token pasting.
