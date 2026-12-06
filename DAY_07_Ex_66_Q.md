Day 7 — Exercise 66: Volatile and Register Access

Concepts: volatile, memory-mapped registers, pointers, bit manipulation and register access.

1. Objective
Write a C program to simulate a hardware control register using the volatile keyword and perform register read, write, bit set, bit clear and bit toggle operations.

2. Input
volatile uint32_t CONTROL_REG = 0x00000000U;

#define MOTOR_ENABLE    (1UL << 0U)
#define MOTOR_DIR       (1UL << 1U)
#define MOTOR_BRAKE     (1UL << 2U)
#define MOTOR_FAULT     (1UL << 3U)

- Register bit configuration:
    
    Bit 7   Bit 6   Bit 5   Bit 4   Bit 3   Bit 2   Bit 1   Bit 0 
    0       0       0       0       0       0       0       0 
    RSVD    RSVD    RSVD    RSVD    FLT     BRK     DIR     EN 

Lower eight bits of the 32-bit simulated control register. Bits 4-31 are reserved. 

Bit	    Register field	    Purpose
0	    MOTOR_ENABLE	    Enable motor
1	    MOTOR_DIR	        Control direction
2	    MOTOR_BRAKE	        Enable brake
3	    MOTOR_FAULT	        Fault indication
4–31	Reserved	        Leave unchanged

3. Programming requirements
- Implement the following functions:
void WriteRegister(volatile uint32_t *reg,
                   uint32_t value);

uint32_t ReadRegister(const volatile uint32_t *reg);

void SetBits(volatile uint32_t *reg,
             uint32_t mask);

void ClearBits(volatile uint32_t *reg,
               uint32_t mask);

void ToggleBits(volatile uint32_t *reg,
                uint32_t mask);

uint8_t IsBitSet(const volatile uint32_t *reg,
                 uint32_t mask);
                 
Function	            Purpose
WriteRegister()	        Write a complete register value
ReadRegister()	        Read the current register value
SetBits()	            Set selected bits
ClearBits()	            Clear selected bits
ToggleBits()	        Toggle selected bits
IsBitSet()	            Return 1 if all selected bits are set

Conditions:
- Use stdio.h and stdint.h.
- Use volatile-qualified register pointers.
- Validate NULL pointers; return zero for invalid read/check operations.
- Preserve unselected bits during set, clear and toggle operations.
- Return zero from IsBitSet() when the mask is zero.
- Use a simulated register rather than an actual hardware address.

4. Expected output
Perform these operations sequentially:                 
                 
Initial Register    : 0x00000000
Motor Enabled       : 0x00000001
Direction Set       : 0x00000003
Brake Enabled       : 0x00000007
Brake Disabled      : 0x00000003
Direction Toggled   : 0x00000001
Fault Simulated     : 0x00000009

Motor Enable Status : ON
Motor Fault Status  : ACTIVE

Register Reset      : 0x00000000

- Register operation sequence:
    
    Initial value       0x00    0000
    Enable motor        0x01    0001
    Set direction       0x03    0011
    Enable brake        0x07    0111
    Disabl brake        0x03    0011
    Toggle direction    0x01    0001
    Simulate fault      0x09    1001
    Reset register      0x00    0000
    
    Binary representation of bits 3-0 after each operation. 
    
5. Hints
- Write and read register:
*reg = value;

return *reg;

- Set selected bits:
*reg |= mask;

- Clear selected bits:
*reg &= ~mask;

- Toggle selected bits:
*reg ^= mask;

- Check selected bits:
return ((*reg & mask) == mask) ? 1U : 0U;

Perform pointer and mask validation before these operations.

6. Boundary test cases

Operation	    Initial value	Mask	Result
Set bits	    0x00	        0x03	0x03
Clear bits	    0xFF	        0x03	0xFC
Toggle bits	    0x05	        0x01	0x04
Check bits	    0x09	        0x08	1
Check bits	    0x01	        0x08	0
Check bits	    0xFF	        0x00	0
NULL pointer	—	            —	    Safe rejection

7. Important concepts
Declaration	                    Meaning
uint32_t *reg	                Ordinary read/write pointer
volatile uint32_t *reg	        Pointer to volatile data
const volatile uint32_t *reg	Read-only access to volatile data
volatile uint32_t *const reg	Constant pointer to volatile data

Practical embedded applications: 
    GPIO registers, UART status registers, ADC registers, timer registers, interrupt flags and peripheral drivers.

Remember: 
    volatile tells the compiler that an object's value may change outside normal program execution and that required accesses must not be optimized away.

However, volatile does not guarantee atomicity or thread safety. Real hardware registers may also have special access semantics, such as write-one-to-clear (W1C), where generic read-modify-write operations are inappropriate.

Your task: 
    Write the complete C program implementing all six register access functions.
View complete C program
