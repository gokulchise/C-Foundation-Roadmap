Exercise 121: External Linkage Using extern

Concepts: External linkage, variable declaration, variable definition, header files and multi-file programming.

1. Objective
Develop a multi-file C program that shares system configuration variables between different source files using the extern keyword.

2. Project structure
Exercise_121/
├── main.c
├── config.h
├── config.c
├── controller.h
└── controller.c

3. Input
- Define the following variables inside config.c:
uint16_t system_voltage = 3300U;
uint16_t voltage_threshold = 3000U;
uint8_t system_status = 0U;

- Declare them inside config.h:
extern uint16_t system_voltage;
extern uint16_t voltage_threshold;
extern uint8_t system_status;

4. Programming requirements
- Configuration APIs — config.h:
void Config_Init(void);

bool Config_SetVoltage(uint16_t voltage);

bool Config_SetThreshold(uint16_t threshold);

- Controller APIs — controller.h:
void Controller_Process(void);

void Controller_Display(void);

Conditions:
- Define each shared variable in only one source file.
- Use extern declarations inside the header file.
- Accept voltage and threshold values from 0 to 5000 mV.
- Reject invalid inputs without modifying existing values.
- Set system_status = 1 when voltage is greater than or equal to the threshold.
- Otherwise, set system_status = 0.
- Demonstrate access to shared variables from multiple source files.
- Do not use dynamic memory allocation.

5. External linkage concept

                            config.c 
            Single variable definition - memory allocated here 
                    uint16_t system_voltage = 3300U; 
                                |
                            config.h 
                    Shared declaration 
                extern uint16_t system_voltage;
                         _______|________
                        |                |
                    main.c               controller.c 
            Access shared variable       Access shared variable 

            Both source files access the same underlying object. 

6. Expected output
   
--- External Linkage Using extern ---

Initial Configuration:

System Voltage    : 3300 mV
Voltage Threshold : 3000 mV
System Status     : NORMAL

--- Voltage Monitoring ---

Voltage: 3300 mV | NORMAL
Voltage: 2800 mV | LOW_VOLTAGE
Voltage: 3000 mV | NORMAL
Voltage: 4200 mV | NORMAL
Voltage: 6000 mV | INVALID_VALUE

--- Threshold Update ---

New Threshold     : 4500 mV
System Voltage    : 4200 mV
System Status     : LOW_VOLTAGE

--- Verification ---

Shared Variable Test     : PASSED
Voltage Validation Test  : PASSED
Threshold Validation Test: PASSED
State Preservation Test  : PASSED
Configuration Reset Test : PASSED

External Linkage Status: COMPLETED

7. Test cases
Operation	                            Expected result
Voltage 3300, threshold 3000	        NORMAL
Voltage 2800, threshold 3000	        LOW_VOLTAGE
Voltage 3000, threshold 3000	        NORMAL
Voltage 6000	                        Rejected
Threshold 4500, voltage 4200	        LOW_VOLTAGE
Threshold 6000	                        Rejected
Access variable from multiple files	    Same underlying value
Reset configuration	                    Restore default values

8. Hints
- Variable definition — config.c:
uint16_t system_voltage = 3300U;

- Variable declaration — config.h:
extern uint16_t system_voltage;

- Access shared variable — controller.c:
#include "config.h"

void Controller_Process(void)
{
    system_status =
        (system_voltage >= voltage_threshold) ? 1U : 0U;
}

- Compile the multi-file project:
gcc -std=c11 -Wall -Wextra -Wpedantic \
    main.c config.c controller.c -o ex121

- Verify external linkage:
gcc -std=c11 -c config.c controller.c

nm config.o
nm controller.o

Look for D or B representing defined global data symbols and U representing undefined symbols resolved during linking.

9. Practical embedded applications
Application	                    Shared information
System configuration	        Operating parameters
Motor control	                Speed reference
Battery monitoring	            Voltage thresholds
Fault management	            System fault status
Communication modules	        Shared configuration

Time complexity: O(1) per API call.
Auxiliary space: O(1).

Implementation assumption: 
    Single-threaded execution. Direct external access to writable variables is intentionally demonstrated for learning. Production firmware should generally prefer private static variables with controlled public APIs.

Remember: 
    static restricts linkage; extern typically declares an externally defined object. Multiple declarations can refer to one definition.

