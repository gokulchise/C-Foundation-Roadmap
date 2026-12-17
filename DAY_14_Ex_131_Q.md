Exercise 131: Conditional Compilation and Build Configuration

Concepts: #if, #ifdef, #ifndef, #elif, #else, #endif, #error and compiler-defined macros.


1. Objective
Develop configurable embedded software that supports multiple hardware boards and DEBUG/RELEASE build modes using conditional compilation, without modifying the application source code.

2. Project structure
Exercise_131/
├── main.c
└── config.h


3. Input
- Define the supported board configurations:
#define BOARD_STM32F407  1
#define BOARD_MSP430     2

#ifndef BOARD_TYPE
#define BOARD_TYPE BOARD_STM32F407
#endif

#ifndef DEBUG_MODE
#define DEBUG_MODE 0
#endif


Board configuration parameters:
Parameter	                STM32F407	        MSP430G2553
Configured CPU clock	    168 MHz	            16 MHz
ADC resolution	            12 bits	            10 bits
Assumed ADC reference	    3300 mV	            3300 mV
UART baud rate	            115200	            9600
Sampling interval	        10 ms	            100 ms

4. Programming requirements
- Implement the following functions:
void System_PrintConfiguration(void);

void System_Init(void);

void Sensor_Process(uint16_t raw);

void System_Run(void);


Conditions:
- Select board configuration using #if and #elif.
- Provide default configuration using #ifndef.
- Enable diagnostic messages only when DEBUG_MODE is 1.
- Exclude diagnostic code from RELEASE builds.
- Reject unsupported board types using #error.
- Reject debug mode values other than 0 and 1.
- Calculate the maximum ADC value from the configured resolution.
- Validate ADC inputs and convert valid values to millivolts.
- Compile the same source code for all four build configurations.
- Do not use dynamic memory allocation.

5. Conditional compilation architecture

                Common application source 
                    main.c + config.h 
                        |
                Compile-time board selection 

        STM32F407                   MSP430G2553 
        168MHz                      16Mhz 
        12-bit ADC                  10-bit ADC 
                        |
                Compile-time build mode selection 

        DEBUG                       RELEASE 
        Diagnostics included        Diagnostics excluded 
        
        One source codebase - four build configurstions.

6. Expected output
Build 1 — STM32F407 DEBUG
--- Conditional Compilation ---

Board             : STM32F407
Build Mode        : DEBUG
CPU Clock         : 168000000 Hz
ADC Resolution    : 12 bits
ADC Maximum Value : 4095
ADC Reference     : 3300 mV
UART Baud Rate    : 115200
Sampling Interval : 10 ms

[DEBUG] System initialized
[DEBUG] Processing ADC input: 1024

ADC Voltage       : 825 mV

[DEBUG] Sensor processing completed

System Status     : COMPLETED


Build 2 — MSP430G2553 RELEASE
--- Conditional Compilation ---

Board             : MSP430G2553
Build Mode        : RELEASE
CPU Clock         : 16000000 Hz
ADC Resolution    : 10 bits
ADC Maximum Value : 1023
ADC Reference     : 3300 mV
UART Baud Rate    : 9600
Sampling Interval : 100 ms

ADC Voltage       : 1652 mV

System Status     : COMPLETED


Use raw ADC input 1024 for STM32F407 and 512 for MSP430G2553, selected at compile time.

7. Test cases
Build configuration	                    Expected result
STM32F407 + DEBUG	                    12-bit ADC, diagnostics enabled
STM32F407 + RELEASE	                    12-bit ADC, diagnostics excluded
MSP430 + DEBUG	                        10-bit ADC, diagnostics enabled
MSP430 + RELEASE	                    10-bit ADC, diagnostics excluded
Board type = 99	                        Compilation error
Debug mode = 2	                        Compilation error
No compiler definitions	                STM32F407 RELEASE
ADC input exceeds maximum	            INVALID_INPUT

8. Hints
- Board selection:
#if BOARD_TYPE == BOARD_STM32F407

    #define CPU_CLOCK_HZ 168000000UL
    #define ADC_RESOLUTION_BITS 12U

#elif BOARD_TYPE == BOARD_MSP430

    #define CPU_CLOCK_HZ 16000000UL
    #define ADC_RESOLUTION_BITS 10U

#else

    #error "Unsupported board type"

#endif


- Conditional debug messages:
#if DEBUG_MODE == 1

    printf("[DEBUG] System initialized\n");

#endif


- Compile all four configurations:
# STM32F407 DEBUG
gcc -std=c11 -DBOARD_TYPE=1 -DDEBUG_MODE=1 \
    main.c -o stm32_debug

# STM32F407 RELEASE
gcc -std=c11 -DBOARD_TYPE=1 -DDEBUG_MODE=0 \
    main.c -o stm32_release

# MSP430 DEBUG
gcc -std=c11 -DBOARD_TYPE=2 -DDEBUG_MODE=1 \
    main.c -o msp430_debug

# MSP430 RELEASE
gcc -std=c11 -DBOARD_TYPE=2 -DDEBUG_MODE=0 \
    main.c -o msp430_release


- Compare executable sizes:
size stm32_debug stm32_release
size msp430_debug msp430_release


9. Practical embedded applications
Application	                    Conditional configuration
Board Support Package (BSP)	    Hardware selection
MCU peripheral drivers	        Device-specific parameters
Diagnostic module	            DEBUG/RELEASE logging
Firmware variants	            Feature enable/disable
Product development	            Common firmware codebase
Memory optimization	            Exclude unnecessary features

Time complexity: 
    O(1) per ADC conversion.
Auxiliary space: 
    O(1).
Runtime board-selection overhead: 
    None.

Implementation assumption: 
    These are host-executed simulations of board-specific configurations. Selecting a board macro does not physically configure its clock, ADC or UART peripherals.

Remember: 
    Conditional compilation selects which source code reaches the compiler, whereas ordinary if-else statements express runtime decisions.
