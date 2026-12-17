
Exercise 132: Header Guards and Reusable Module Headers

Concepts: Header guards, multiple inclusion, module interfaces, header dependencies and modular programming.


1. Objective
Develop a modular sensor monitoring application using reusable header files and header guards to prevent multiple-inclusion errors.

2. Project structure
Exercise_132/
├── main.c
├── common.h
├── sensor.h
├── sensor.c
├── monitor.h
└── monitor.c


3. Input
- Common data types — common.h:
typedef enum
{
    STATUS_SUCCESS,
    STATUS_INVALID_VALUE,
    STATUS_NULL_POINTER

} Status_t;

typedef struct
{
    uint16_t temperature;
    uint16_t humidity;

} SensorData_t;


- Configuration constants:
#define TEMPERATURE_MAX   10000U
#define HUMIDITY_MAX      10000U

#define TEMPERATURE_LIMIT 4000U
#define HUMIDITY_LIMIT    8000U


- Sensor samples:
SensorData_t samples[] = {
    {2550U, 6000U},
    {4200U, 6500U},
    {2800U, 8500U},
    {4500U, 9000U},
    {2500U, 11000U}
};


Temperature and humidity use fixed-point representation with a scaling factor of 100.

4. Programming requirements
- Sensor APIs — sensor.h:
Status_t Sensor_Validate(
    const SensorData_t *data);

Status_t Sensor_Copy(
    const SensorData_t *source,
    SensorData_t *destination);


- Monitoring APIs — monitor.h:
Status_t Monitor_Evaluate(
    const SensorData_t *data,
    uint8_t *status);

void Monitor_Display(
    const SensorData_t *data,
    uint8_t status);


Conditions:
- Implement unique header guards in every header file.
- Include common.h in both sensor.h and monitor.h.
- Deliberately include the same headers multiple times in main.c.
- Ensure each header is self-contained.
- Reject invalid temperature and humidity values.
- Validate pointer parameters.
- Preserve output parameters on failure.
- Separate API declarations from function definitions.
- Do not use dynamic memory allocation or #pragma once.

5. Header dependency architecture

                                    main.c 
                            Includes all three headers 
                                        |
                     ___________________|_______________________
                    |                                           |
                sensor.h                                    monitor.h 
                Sensor APIs                                 Monitoring APIs 

                SENSOR_H guard                              MONITOR_H guard 
                    |___________________________________________|
                                        |
                                    common.h 
                    Shared structures, status codes and constants 

                                COMMON_H guard

Although common.h is included through multiple paths, its guarded contents are processed only once per translation unit.

6. Expected output
--- Header Guards and Reusable Module Headers ---

--- Sensor Monitoring ---

Temperature  Humidity  Status
-------------------------------------
25.50 C      60.00 %   NORMAL
42.00 C      65.00 %   HIGH_TEMPERATURE
28.00 C      85.00 %   HIGH_HUMIDITY
45.00 C      90.00 %   BOTH_HIGH
25.00 C     110.00 %   INVALID_VALUE

--- Verification ---

Multiple Inclusion Test  : PASSED
Sensor Validation Test   : PASSED
Sensor Copy Test         : PASSED
Monitor Evaluation Test  : PASSED
Threshold Boundary Test  : PASSED
NULL Pointer Test        : PASSED
Output Preservation Test : PASSED

Header Guard Status: COMPLETED


7. Test cases
Operation	                    Expected result
Include common.h twice	        Compilation succeeds
Include sensor.h twice	        Compilation succeeds
Include monitor.h twice	        Compilation succeeds
Temperature = 25.50°C	        NORMAL, if humidity is below limit
Temperature ≥ 40°C	            Status bit 0 set
Humidity ≥ 80%	                Status bit 1 set
Both limits reached	            BOTH_HIGH (3)
Humidity = 110%	                INVALID_VALUE
NULL pointer	                NULL_POINTER
Invalid sensor copy	            Destination unchanged
Invalid monitor input	        Output status unchanged

8. Hints
- Standard header guard:
#ifndef COMMON_H
#define COMMON_H

// Header declarations 

#endif


- Deliberate multiple inclusion — main.c:
#include "common.h"
#include "sensor.h"
#include "monitor.h"

#include "common.h"
#include "sensor.h"
#include "monitor.h"


- Compile the multi-file project:
gcc -std=c11 -Wall -Wextra -Wpedantic \
    -Wconversion -Werror \
    main.c sensor.c monitor.c -o ex132

./ex132


- Inspect preprocessed output:
gcc -std=c11 -E -P main.c -o main.i


Temporarily remove the common.h header guard and observe the resulting type redefinition errors. Restore it afterward.

9. Practical embedded applications
Module	                Header file
GPIO driver	            gpio.h
RCC driver	            rcc.h
UART driver	            uart.h
ADC driver	            adc.h
Shared firmware types	common.h
Board configuration	    config.h

Time complexity: 
    O(1) per sensor operation.
Auxiliary space: 
    O(1).
Runtime overhead from header guards: 
    None.

Implementation assumption: 
    Single-threaded application with simulated sensor measurements.

Remember: 
    Header guards prevent repeated inclusion within a translation unit. They do not prevent multiple-definition linker errors caused by defining ordinary external variables or functions in header files.
