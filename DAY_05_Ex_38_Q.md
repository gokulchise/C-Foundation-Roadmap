Day 5 - Exercise 38: Multi-bit Register Field Manipulation 

In Exercise 37, you learned how to SET, CLEAR, TOGGLE, and READ individual bits.

Now we'll move to a more practical embedded firmware concept: "modifying multiple bits inside a register without affecting the other bits".

This technique is widely used in STM32, MSP430, TM4C, and other microcontrollers. 

-> Exercise 38 - Register Field Control 
    Topic: Bit masks, multi-bit fields, shifting, field extraction, field insertion, parameter validation. 
    Goal: Develop reusable C functions for an 8-bit peripheral configuration register. 

1. What is a multi-bit register field? 
    A register can contain several independent configuration fields. 
    For example, consider this fictional 8-bit peripheral configuration register:
    - PHERIPHERAL_CONFIG - 8 bit register:
    B7      B6      B5      B4      B3      B2      B1      B0 
    0       0       0       0       0       0       0       0 
-> MODE (Bits 7-6) 
-> SPEED (Bits 5-3) 
-> PULL (Bits 2-1) 
-> ENABLE (Bits 0) 

These are simulated fields for learning purposes, not a specific MCU's actual register layout. 

2. How to create a field mask:
    Suppose we want to modify the SPEED field, which occupies bits 5,4, and 3. 
-> Field width = 3 bits.
-> Starting position = 3. 
-> The unshifted mask is:       0000 0111 => 0x07 
-> Shift the mask left by 3:    0011 1000 => 0x38 

The C expression is:
    uint8_t speedMask = (uint8_t) (0x07U << 3);
Now we can isolate the SPEED field without changing the other bits. 

3. Three important operations:
    A. Extract a field:
    Given:
        Register    = 1010 1101 => 0xAD 
        Mask        = 0011 1000 => 0x38 
        
    Apply "AND", then shift right:
        uint8_t speed = (uint8_t) ((reg & 0x38U) >> 3);
    
    Result:
        SPEED = 101 (binary) = 5 
    
    B. Clear a field
    To Clear bits 5-3:
        reg = (uint8_t) (reg & ~0x38U);
    
    Other bits remain unchanged.
    
    C. Insert a new field value:
    Support "SPEED" must change to '3' (011 binary).
        reg = (uint8_t) ((reg & ~0x38U) | ((3U << 3) & 0x38U));
    
    The old "SPEED" field is cleared, then the new value is inserted. 
    
Important: Simply using "OR" to insert a new field is insufficient because existing 1-bits may need to become 0. 

4. Exercise 38- Your programming assignment:
    Write a C program that configures the fictional 8-bit peripheral register using reusable functions. 

Required function interfaces:
    - uint8_t Register_SetField (uint8_t reg, uint8_t position, uint8_t width, uint8_t value);
    - uint8_t Register_GetField (uint8_t reg, uint8_t position, uint8_t width);
    - uint8_t Register_ClearField(uint8_t reg, uint8_t position, uint8_t width);
    
Validation requirements:
For all three functions:
    - "width" must be between 1 and 8. 
    - "position" must be between 0 and 7.
    - "position + width" must not exceed 8. 
For "Register_SetField()", the value must fit within the selected field width. 

If parameters are invalid, "Register_SetField()" and "Register_ClearField()" must return the register unchanged. "Register_GetField" must return "0XFF" 
for invalid parameters.

For this exercise, "Register_GetField()" must also return "0xFF" when the parameters are valid but the extracted value is "0xFF". 
This is intentional ambiguity in the simple return-valud API; a production implementation should use a separate status code and output pointer. 

6. Required execution sequence:
Start with:
    uint8_t configReg = 0x00U;

Perform these operations in order:
    Step        Operation                       Expected register 
    1           Set MODE = 2                    0x80  
    2           Set SPEED = 5                   0xA8 
    3           Set PULL = 1                    0xAA 
    4           Set ENABLE = 1                  0xAB 
    5           Read SPEED field                Value = 5 
    6           Change SPEED = 3                0x9B 
    7           Clear PULL field                0x99 
    
Expected final output:
    =============================================
         PERIPHERAL REGISTER CONFIGURATION 
    =============================================
    
    Operation               HEX         BINARY 
    ---------------------------------------------
    Initial Register        0x00        0000 0000 
    MODE = 2                0x80        1000 0000 
    SPEED = 5               0xA8        1010 1000 
    PULL = 1                0xAA        1010 1010 
    ENABLE = 1              0xAB        1010 1011 
    Read SPEED              5 
    SPEED = 3               0x9B        1001 1011 
    Clear PULL              0x99        1001 1001 
    
    Final Register          0x99        1001 1001 
    
7. Coding hints - No complete solution:
-> Hint 1: Generate a mask of the required width:
    uint16_t fieldMask = (uint16_t) ((1U << width) - 1U);
Using a sufficiently wide unsigned type avoids problems when the field width is 8. 

-> Hint 2: Move the mask into position 
    fieldMask <<= position; 
    
-> Hint 3: Extract a field:
    (reg & fieldMask) >> position; 

-> Hint 4: Insert a field:
    First clear the existing field bits, then "OR" the shifted new value into the register. 
    
-> Hint 5: Validate before shifting:
    Check "position, width, " and whether the field fits inside the register.  Check that the value fits before modying the register. 
