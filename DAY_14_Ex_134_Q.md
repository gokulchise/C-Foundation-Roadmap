Exercise 134: Statement Macros and Variadic Diagnostics

Concepts: Multi-statement macros, do-while(0), variadic macros, __VA_ARGS__, __FILE__, __LINE__ and conditional logging.


1. Objective
Develop a configurable firmware diagnostic system using safe multi-statement macros and variadic logging macros with compile-time enable/disable functionality.

2. Input
#ifndef DEBUG_ENABLE
#define DEBUG_ENABLE 1
#endif

#define LOG_LEVEL_ERROR   1U
#define LOG_LEVEL_WARNING 2U
#define LOG_LEVEL_INFO    3U

#ifndef LOG_LEVEL
#define LOG_LEVEL LOG_LEVEL_INFO
#endif

uint32_t sensor_value = 250U;
uint32_t error_count = 0U;

volatile uint32_t control_reg = 0U;


3. Programming requirements
- Implement the following macros:
SET_BITS(reg, mask)

CLEAR_BITS(reg, mask)

RESET_VARIABLES(a, b)

LOG_INFO(...)

LOG_WARNING(...)

LOG_ERROR(...)

CHECK_CONDITION(condition)


- Implement the following functions:
void Macro_TestStatements(void);

void Diagnostic_TestLogging(void);

void Diagnostic_TestConditions(void);

void Diagnostic_TestSideEffects(void);


Conditions:
- Wrap multi-statement macros using do { ... } while (0).
- Ensure statement macros work correctly inside if-else blocks.
- Use __VA_ARGS__ to support formatted diagnostic messages.
- Include __FILE__ and __LINE__ in error diagnostics.
- Filter messages using the configured log level.
- Disable all logging when DEBUG_ENABLE is 0.
- Ensure disabled logging does not evaluate its arguments.
- Evaluate CHECK_CONDITION() exactly once and report failures without terminating the program.
- Preserve unrelated register bits.
- Verify results using assertions.
- Do not use dynamic memory allocation.

4. Statement macro concept

    - Unsafe macro:
        #define RESET(a, b) \ 
            (a) = 0; \ 
            (b) = 0; 
                |
        Multiple independent statements [ Can break if-else logic ].

    - Safe statement macro:
        #define RESET(a, b) \ 
            do {    \ 

                (a) = 0;    \ 
                (b) = 0;    \
            
            } while(0)
                |
        One compound statement [ Compatible with if-else logic ] 

5. Expected output
DEBUG enabled — INFO log level:
--- Statement Macros and Variadic Diagnostics ---

--- Statement Macro Operations ---

Initial Register : 0x00000000
Set Bits         : 0x00000005
Clear Bits       : 0x00000004

Before Reset:
Sensor Value     : 250
Error Count      : 5

After Reset:
Sensor Value     : 0
Error Count      : 0

--- Diagnostic Logging ---

[INFO] System initialized
[INFO] Sensor value: 250
[WARNING] Temperature limit reached
[ERROR] Sensor communication failed

--- Condition Checking ---

[ERROR] ex134.c:<line>: Condition failed: sensor_value < 100U

--- Side Effect Test ---

Diagnostic Argument Evaluations: 1

--- Verification ---

Statement Macro Test     : PASSED
If-Else Compatibility    : PASSED
Register Operation Test  : PASSED
Variable Reset Test      : PASSED
Condition Checking Test  : PASSED
Log Filtering Test       : PASSED
Side Effect Test         : PASSED

Diagnostic Macro Status: COMPLETED


6. Test cases
Operation	                            Expected result
SET_BITS(reg, 0x05U)	                Register = 0x05
CLEAR_BITS(reg, 0x01U)	                Register = 0x04
RESET_VARIABLES(a, b)	                Both become zero
Statement macro inside if-else	        Correct execution
"LOG_INFO(""Value: %u"", 250U)"	        Formatted message
CHECK_CONDITION(5U > 2U)	            No error message
CHECK_CONDITION(5U > 10U)	            Error diagnostic
"LOG_INFO(""Value: %u"", count++)"	    One increment when enabled
DEBUG_ENABLE = 0	                    No diagnostic output or logging argument evaluation

- Log-level filtering:
Configuration	    ERROR	    WARNING	    INFO
    Level 1	        Yes	        No	        No
    Level 2	        Yes	        Yes	        No
    Level 3	        Yes	        Yes	        Yes
    Debug disabled	No	        No	        No

7. Hints
- Safe multi-statement macro:
#define RESET_VARIABLES(a, b) \
    do { \
        (a) = 0U; \
        (b) = 0U; \
    } while (0)


- Conditional variadic logging macro:
#if DEBUG_ENABLE && LOG_LEVEL >= LOG_LEVEL_INFO

#define LOG_INFO(...) \
    do { \
        printf("[INFO] "); \
        printf(__VA_ARGS__); \
        putchar('\n'); \
    } while (0)

#else

#define LOG_INFO(...) do { } while (0)

#endif


- Source location diagnostics:
__FILE__
__LINE__


- Condition stringification:
#condition


- Compile different configurations:
# DEBUG — All messages
gcc -std=c11 -DDEBUG_ENABLE=1 -DLOG_LEVEL=3 \
    ex134.c -o ex134_debug

# DEBUG — Errors only
gcc -std=c11 -DDEBUG_ENABLE=1 -DLOG_LEVEL=1 \
    ex134.c -o ex134_error

# RELEASE — Logging disabled
gcc -std=c11 -DDEBUG_ENABLE=0 \
    ex134.c -o ex134_release


8. Practical embedded applications
Application	                    Macro usage
Peripheral drivers	            Register manipulation
UART diagnostics	            Formatted debug messages
Fault manager	                Error reporting
Sensor monitoring	            Warning messages
Firmware debugging	            File and line identification
Production firmware	            Compile-time diagnostic exclusion

Time complexity: 
    O(1) for fixed-size register and reset operations; logging depends on message length and output implementation.
Auxiliary space: 
    O(1) for register operations.

Implementation assumptions: 
    Simulated read/write registers, single-threaded execution and standard C11 variadic macros. Each enabled logging call must include a format string. Diagnostic condition checks must remain active even when logging is disabled.

Remember: 
    do-while(0) makes multi-statement macros behave syntactically like a single statement, while __VA_ARGS__ enables flexible formatted diagnostics.
