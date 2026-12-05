Day 5 — Exercise 46: Safe Control-register Update

Concepts: Read-Modify-Write (RMW), bit masking, register configuration and reserved-bit preservation.

1. Objective
Write a C program to safely update selected fields of a control register without modifying unrelated or reserved bits.

2. Input
uint8_t control_reg = 0xA5U;

uint8_t enable    = 1U;
uint8_t mode      = 2U;
uint8_t speed     = 3U;
uint8_t interrupt = 1U;

Register definition
Bits	    Field	    Mask	Valid values
B0	        ENABLE	    0x01	0–1
B2–B1	    MODE	    0x06	0–3
B4–B3	    SPEED	    0x18	0–3
B5	        INTERRUPT	0x20	0–1
B7–B6	    RESERVED	0xC0	Do not modify

- 8-bit control register:
    
     RESERVED   |  INT   |    SPEED     |     MODE      |   EN 
    B7      B6      B5      B4      B3      B2      B1      B0
    1       0   |   1    |  0       0   |   1       0   |   1 
        10      |   1    |      00      |      10       |   1 
    
    Original register: 0xA5 (1010 0101)
    
3. Programming requirements
Implement the following five functions:

uint8_t SetEnable(uint8_t reg, uint8_t enable);

uint8_t SetMode(uint8_t reg, uint8_t mode);

uint8_t SetSpeed(uint8_t reg, uint8_t speed);

uint8_t SetInterrupt(uint8_t reg, uint8_t interrupt);

uint8_t UpdateControlRegister(uint8_t reg,
                              uint8_t enable,
                              uint8_t mode,
                              uint8_t speed,
                              uint8_t interrupt);
                              
- Function	            Purpose
SetEnable()	            Update B0
SetMode()	            Update B2–B1
SetSpeed()	            Update B4–B3
SetInterrupt()	        Update B5
UpdateControlRegister()	Validate and update all four fields

Conditions:
- Use macros and bitwise operators.
- Clear the target field before inserting a new value.
- Preserve all unrelated and reserved bits.
- Return the original register if an input is invalid.
- If any input to UpdateControlRegister() is invalid, reject the entire update.
- Do not use loops.

4. Expected output                              

Original Register       : 0xA5

Enable                  : 1
Mode                    : 2
Speed                   : 3
Interrupt               : 1

Updated Register        : 0xBD
Changed Bits            : 0x18

Reserved Bits Preserved : YES

5. Boundary test cases

Original	Enable	Mode	Speed	INT	    Expected
0xA5	    1	    2	    3	    1	    0xBD
0x00	    1	    3	    3	    1	    0x3F
0xFF	    0	    0	    0	    0	    0xC0
0xC0	    1	    3	    3	    1	    0xFF
0xA5	    1	    4	    3	    1	    0xA5 (Invalid)
0xA5	    2	    2	    3	    1	    0xA5 (Invalid)

6. Hints
- Clear the target field:
    reg &= (uint8_t)~MASK;

- Insert the new field value:
    reg |= (uint8_t)((value << POSITION) & MASK);
    
- General Read-Modify-Write expression:
    reg = (uint8_t)((reg & ~MASK) |
               ((value << POSITION) & MASK));
               
- Verify reserved bits:
    (original_reg & 0xC0U) == (updated_reg & 0xC0U)
    
Practical application: 
    GPIO configuration, timer configuration, motor control, UART, SPI and I2C peripheral configuration.

Note: 
    This exercise assumes an ordinary read/write register without concurrent updates. 
    Actual hardware registers with W1C, read-to-clear or other special access behavior require different handling.

Task: 
    Implement all five functions and verify the boundary conditions.

