Exercise 136: Capstone — Configurable Telemetry Module

Concepts: Object-like macros, function-like macros, static inline functions, conditional compilation, header guards, variadic diagnostics and compile-time assertions.


1. Objective
Develop a configurable embedded telemetry module that converts ADC measurements into millivolts and constructs a validated four-byte binary communication frame.

The same source code must support STM32F407 and MSP430G2553 configurations, with optional diagnostic logging.

2. Project structure
Exercise_136/
├── main.c
├── config.h
├── common.h
├── diagnostic.h
├── adc.h
├── telemetry.h
└── telemetry.c

3. Telemetry frame format:

    Byte 0          Byte 1          Byte 2          Byte 3 
    0xA5            MSB             LSB             SUM 
    Sync         Voltage high    Voltage Low       Checksum 

    Example: ADC = 2048 -> 1650 mV 

        A5          06              72              1D 

    Checksum = (0xA5 + 0x06 + 0x72) & 0xFF = 0x1D 

6. Expected output
--- Configurable Telemetry Module ---

Board             : STM32F407
ADC Resolution    : 12 bits
ADC Maximum Value : 4095
Reference Voltage : 3300 mV
UART Baud Rate    : 115200
Frame Size        : 4 bytes
Debug Mode        : ENABLED

--- Telemetry Encoding ---

ADC     Voltage     Frame
-----------------------------------------
0       0 mV        A5 00 00 A5
1024    825 mV      A5 03 39 E1
2048    1650 mV     A5 06 72 1D
3072    2476 mV     A5 09 AC 5A
4095    3300 mV     A5 0C E4 95
5000    INVALID_ADC

--- Telemetry Decoding ---

Received Frame : A5 06 72 1D
Decoded Voltage: 1650 mV

--- Verification ---

ADC Conversion Test      : PASSED
Frame Encoding Test       : PASSED
Frame Decoding Test       : PASSED
Checksum Validation Test  : PASSED
Invalid ADC Test          : PASSED
Invalid Frame Test        : PASSED
NULL Pointer Test         : PASSED
Buffer Capacity Test      : PASSED
Output Preservation Test : PASSED
Macro Expansion Test      : PASSED

Capstone Status: COMPLETED


Additional diagnostic messages may appear in DEBUG builds.


10. Practical embedded applications
- Industrial sensor data transmission.
- UART-based diagnostic communication.
- STM32 ADC measurement reporting.
- Motor controller feedback telemetry.
- Embedded binary communication protocols.

Time complexity: O(1) per fixed-size frame encoding or decoding; O(N) for the general checksum function.
Auxiliary space: O(1).
Telemetry frame size: 4 bytes.

Dynamic memory allocation: None.

Implementation assumptions: Host-simulated ADC measurements, single-threaded execution and fixed-length telemetry frames. The additive checksum provides basic error detection, not the stronger protection of a CRC. Physical UART transmission is outside this exercise.

Remember: Well-designed embedded software combines compile-time configuration safety, modular architecture and defensive runtime validation.
