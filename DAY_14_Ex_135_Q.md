Exercise 135: Compile-Time Assertions and Configuration Invariants

Concepts: _Static_assert, constant expressions, compile-time validation, buffer configuration and firmware safety.


1. Objective
Develop an embedded firmware configuration module that detects invalid hardware parameters, buffer sizes and memory requirements during compilation using C11 _Static_assert.

2. Project structure
Exercise_135/
├── main.c
└── config.h

5. Compile-time validation concept

        Firmware Configuration 
        config.h
            |
        Compile-time validation 
        _Static_assert(condition, "message");
            |
         ____|__________________________
        |                               |
    Valid configuration            Invalid configuratoin 
    Compilation succeeds            Compilation error 
    Executable generated            Build fails 

6. Expected output
--- Compile-Time Assertions ---

--- Firmware Configuration ---

ADC Resolution    : 12 bits
ADC Maximum Value : 4095
ADC Reference     : 3300 mV
UART Baud Rate    : 115200
RX Buffer Size    : 128 bytes
TX Buffer Size    : 256 bytes
Sensor Count      : 4
Sampling Interval : 10 ms

--- Memory Analysis ---

RAM Budget        : 512 bytes
RX Buffer         : 128 bytes
TX Buffer         : 256 bytes
Total Buffer Size : 384 bytes
Remaining Budget  : 128 bytes
Budget Utilization: 75.00%

--- Configuration Verification ---

Data Type Validation       : PASSED
ADC Configuration          : PASSED
UART Configuration         : PASSED
Buffer Size Validation     : PASSED
Power-of-Two Validation    : PASSED
Sensor Configuration       : PASSED
Sampling Configuration     : PASSED
Memory Budget Validation   : PASSED

System Initialized Successfully

Compile-Time Assertion Status: COMPLETED


- UART buffer memory allocation

    384 / 512 B     [ 75% used ] 
    - Rx buffer = 128 B 
    - Tx buffer = 256 B 
    - Remaining budget = 128 B 

9. Practical embedded applications
Application	                    Compile-time validation
UART ring buffer	            Power-of-two buffer capacity
ADC driver	                    Supported resolution
Communication protocol	        Packet size
Memory management	            Static buffer budget
Peripheral drivers	            Hardware configuration limits
Firmware portability	        Data type sizes

Time complexity: O(1) for runtime configuration reporting.
Compile-time assertion runtime overhead: Zero.
Dynamic memory allocation: None.

Implementation assumptions: 
    The configuration ranges are exercise-specific design constraints, not universal hardware limits. The RAM budget covers only the two UART buffers, not total firmware SRAM consumption.

Remember: 
    assert() detects problems during execution, whereas _Static_assert detects invalid constant expressions during compilation.

