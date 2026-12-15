Exercise 120: Internal Linkage Using static

Concepts: Internal linkage, private variables, private functions, encapsulation and modular programming.

1. Objective
Develop a modular sensor management program using static variables and functions to prevent direct access to internal module data from other source files.

2. Project structure
Exercise_120/
│
├── main.c
├── sensor.c
└── sensor.h

3. Input
- Declare the following private variables inside "sensor.c":
static uint16_t sensor_value = 0U;
static uint32_t update_count = 0U;

#define SENSOR_MAX_VALUE 4095U

- Sensor input values:
uint16_t samples[] = {
    1000U, 2048U, 4095U, 5000U
};

4. Programming requirements
- Public APIs — sensor.h:
typedef enum
{
    SENSOR_SUCCESS,
    SENSOR_INVALID_VALUE,
    SENSOR_NULL_POINTER

} SensorStatus_t;

void Sensor_Init(void);

SensorStatus_t Sensor_Update(uint16_t value);

SensorStatus_t Sensor_GetValue(uint16_t *value);

uint32_t Sensor_GetUpdateCount(void);

- Private function — sensor.c:
static bool Sensor_IsValid(uint16_t value);

Conditions:
- Declare internal variables using static.
- Declare the validation function using static.
- Accept sensor values from 0 to 4095.
- Increment the update counter only after successful updates.
- Prevent counter wraparound using saturation.
- Preserve internal state when validation fails.
- Access module data from main.c only through public APIs.
- Do not use dynamic memory allocation.

5. Module architecture

                                main.c 
                            Application layer 
                                    |
                        Access through public APIs 
                                    |
                                sensor.h 
                            Sensor_Init();
                            Sensor_Update();
                            Sensor_GetValue();
                            Sensor_GetUpdateCount();
                                    |
                                sensor.c 
                                    |
                            Private module members 
                        static sensor_value;
                        static update_count;
                        static Sensor_IsValid(); 
            Internal linkage - inaccessible by name from other translation units 

6. Expected output
--- Internal Linkage Using static ---

Sensor Initialized

Initial Sensor Value : 0
Initial Update Count : 0

--- Sensor Updates ---

Input: 1000 | SUCCESS
Input: 2048 | SUCCESS
Input: 4095 | SUCCESS
Input: 5000 | INVALID_VALUE

Final Sensor Value : 4095
Total Valid Updates: 3

--- Verification ---

Initialization Test     : PASSED
Valid Update Test       : PASSED
Invalid Update Test     : PASSED
NULL Pointer Test       : PASSED
State Preservation Test : PASSED
Reset Test              : PASSED

Internal Linkage Status: COMPLETED

7. Test cases
Operation	                    Expected result
Initialize sensor	            Value = 0, Count = 0
Update with 1000	            SUCCESS
Update with 2048	            SUCCESS
Update with 4095	            SUCCESS
Update with 5000	            INVALID_VALUE
Get sensor value with NULL	    NULL_POINTER
Get update count	            3
Invalid update	                Previous state preserved
Reinitialize sensor	            Value = 0, Count = 0

8. Hints
- Private module variable:
static uint16_t sensor_value = 0U;

- Private validation function:
static bool Sensor_IsValid(uint16_t value)
{
    return value <= SENSOR_MAX_VALUE;
}

- Compile the multi-file project:
gcc -std=c11 -Wall -Wextra -Wpedantic \
    main.c sensor.c -o ex120

- Verify internal linkage using:
gcc -std=c11 -O0 -c sensor.c -o sensor.o

nm sensor.o

Look for lowercase b, d and t symbols representing local BSS, initialized data and code symbols, respectively.
9. Practical embedded applications
Application	                Private module data
ADC driver	                Conversion state
UART driver	                Receive buffer and indices
Motor driver	            Motor speed and direction
GPIO driver	                Internal configuration
Fault manager	            Fault flags and counters
State machine	            Current state

Time complexity: O(1) per API call.
Auxiliary space: O(1).

Implementation assumption: 
    Single-threaded execution. Internal linkage restricts access by identifier across translation units; it is not hardware memory protection.

Remember: 
    File-scope static restricts linkage, while function-local static provides persistent storage duration.
