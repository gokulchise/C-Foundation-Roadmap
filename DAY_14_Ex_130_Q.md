Exercise 130: Static Inline Functions for Typed Register Operations

Concepts: static inline, typed register access, volatile pointers, bit manipulation and read-modify-write operations.


1. Objective
Develop reusable, type-checked register manipulation functions using static inline instead of function-like macros to perform safe bit-level operations on simulated hardware registers.

2. Input
volatile uint32_t CONTROL_REG = 0x00000000U;
volatile uint32_t STATUS_REG  = 0x000000A5U;


- Define the following bit masks:
#define ENABLE_MASK     (1UL << 0U)
#define MODE_MASK       (1UL << 1U)
#define INTERRUPT_MASK  (1UL << 2U)
#define ERROR_MASK      (1UL << 7U)

#define SPEED_POS       8U
#define SPEED_MASK      (0x0FUL << SPEED_POS)


3. Programming requirements
- Status codes:
typedef enum
{
    REG_SUCCESS,
    REG_NULL_POINTER,
    REG_INVALID_POSITION,
    REG_INVALID_VALUE

} RegStatus_t;


- Implement the following static inline functions:
static inline RegStatus_t REG_SetBits(
    volatile uint32_t *reg, uint32_t mask);

static inline RegStatus_t REG_ClearBits(
    volatile uint32_t *reg, uint32_t mask);

static inline RegStatus_t REG_ToggleBits(
    volatile uint32_t *reg, uint32_t mask);

static inline RegStatus_t REG_ReadBits(
    const volatile uint32_t *reg,
    uint32_t mask, uint32_t *result);

static inline RegStatus_t REG_WriteField(
    volatile uint32_t *reg,
    uint32_t mask, uint8_t position,
    uint32_t value);


Conditions:
- Validate all pointer parameters.
- Preserve unrelated register bits.
- Evaluate function arguments only once.
- Reject invalid shift positions (32 or greater).
- Reject field values that exceed the field capacity.
- For field operations, accept only nonzero, contiguous masks aligned with the supplied position.
- Preserve register contents and output parameters on failure.
- Use no dynamic memory allocation.

4. Register layout

    CONTROL_REG - Lower 16 bits
    15      14      13      12      11      10      9       8       7       6       5       4       3       2       1       0
    0       0       0       0       0       0       0       0       0       0       0       0       0       0       0       0
                                    |_______________________|   |_______|                               |_______|________|______|
                                        SPEED [11:8]                ERR                                    INT     MODE     EN 

    Bits            Function 
    0               Enable 
    1               Operating MODE
    2               Interrupt enable 
    7               Error 
    11:8            Speed configuration (0-15)
    Others          Reserved - Preserve

5. Expected output
--- Static Inline Register Operations ---

Initial CONTROL_REG : 0x00000000

Set ENABLE          : 0x00000001
Set MODE            : 0x00000003
Set INTERRUPT       : 0x00000007
Clear MODE          : 0x00000005
Toggle ENABLE       : 0x00000004
Write SPEED = 10    : 0x00000A04

--- Register Read Operations ---

STATUS_REG          : 0x000000A5
Error Bit           : SET
Interrupt Bit       : SET
Speed Field         : 10

--- Verification ---

Set Bits Test            : PASSED
Clear Bits Test          : PASSED
Toggle Bits Test         : PASSED
Read Bits Test           : PASSED
Write Field Test         : PASSED
NULL Pointer Test        : PASSED
Invalid Position Test    : PASSED
Invalid Field Value Test : PASSED
Invalid Mask Test        : PASSED
Bit Preservation Test   : PASSED
Single Evaluation Test   : PASSED

Register Operation Status: COMPLETED


6. Test cases
Operation	                        Expected result
Set bits	                        0x00 → 0x03
Clear bit 1	                        0x07 → 0x05
Toggle bit 0	                    0x05 → 0x04
Read error mask from 0xA5	        0x80
Write speed = 10	                0x00000A04
Write speed = 15	                SUCCESS
Write speed = 16	                INVALID_VALUE
Position = 32	                    INVALID_POSITION
Mask = 0	                        INVALID_VALUE
NULL register pointer	            NULL_POINTER
Invalid field operation	            Register unchanged

7. Hints
- Set bits:
*reg |= mask;


- Clear bits:
*reg &= ~mask;


- Toggle bits:
*reg ^= mask;


- Read bits:
*result = *reg & mask;


- Write a field after validation:
*reg = (*reg & ~mask) |
       ((value << position) & mask);


- Compile and execute:
gcc -std=c11 -Wall -Wextra -Wpedantic \
    -Wconversion -Werror \
    -fsanitize=undefined ex130.c -o ex130

./ex130


8. Practical embedded applications
STM32 peripheral	Register operation
GPIO	            Configure pin modes
RCC	                Enable peripheral clocks
USART	            Enable communication and interrupts
ADC	                Configure resolution
TIM	                Configure operating modes
SPI	                Configure communication settings
EXTI	            Configure interrupt masks

Time complexity: 
    O(1) per operation.
Auxiliary space: 
    O(1).

Implementation assumption: 
    Use simulated, ordinary read/write registers with single-threaded access.

Important: 
    Generic read-modify-write operations are not suitable for all hardware registers, particularly write-one-to-clear, write-only and read-to-clear registers. The volatile qualifier does not guarantee atomicity.

Remember: 
    Static inline functions provide typed parameters and single argument evaluation, making them useful for reusable peripheral driver development.
