Day 5 — Exercise 37: Bit Manipulation in Embedded C

1. Why bit manipulation matters in embedded systems
Microcontrollers use registers to control peripherals such as GPIO, UART, SPI, timers, and ADCs.

For example, imagine an 8-bit GPIO output register:
GPIO Output Register — 8 bits
B7  B6  B5  B4  B3  B2  B1  B0
0   0   0   0   1   0   0   0

Binary: 0000 1000       0x08

Here, bit 3 is HIGH and all other bits are LOW.
In embedded C, we frequently need to change one bit without affecting the others.

2. Essential bitwise operations
Operation	    C operator	    Embedded application
Set bit	            \|	        Turn ON a GPIO output
Clear bit	        & ~	        Turn OFF a GPIO output
Toggle bit	        ^	        Toggle an LED
Check bit	        &	        Read a status flag
Shift left	        <<	        Generate a bit mask
Shift right	        >>	        Extract bit fields

Example: Set bit 3
uint8_t gpioReg = 0x00;
gpioReg |= (1U << 3);

Result:
Before : 0000 0000
Mask   : 0000 1000
After  : 0000 1000

Example: Clear bit 3
gpioReg &= (uint8_t)~(1U << 3);

Result:
Before : 0000 1000
After  : 0000 0000

Example: Toggle bit 3
gpioReg ^= (1U << 3);
This changes bit 3 from 0 to 1 or from 1 to 0.

3. Exercise 37 — Your programming task
Write a C program that simulates an 8-bit GPIO output register.
- Initial conditions
uint8_t gpioReg = 0x00;

Perform these operations in the given order:
1. Set bit 2.
2. Set bit 5.
3. Clear bit 2.
4. Toggle bit 5.
5. Set bit 7.
6. Check whether bit 7 is HIGH or LOW.

Expected register values
Step	    Operation	    Hex	    Binary
Initial	    Reset	        0x00	00000000
1	        Set bit 2	    0x04	00000100
2	        Set bit 5	    0x24	00100100
3	        Clear bit 2	    0x20	00100000
4	        Toggle bit 5	0x00	00000000
5	        Set bit 7	    0x80	10000000
6	        Check bit 7	    HIGH	—

4. Coding requirements
Create four functions with the following interfaces:
uint8_t GPIO_SetBit(uint8_t reg, uint8_t bitPosition);

uint8_t GPIO_ClearBit(uint8_t reg, uint8_t bitPosition);

uint8_t GPIO_ToggleBit(uint8_t reg, uint8_t bitPosition);

uint8_t GPIO_ReadBit(uint8_t reg, uint8_t bitPosition);

For this exercise, each function must validate that bitPosition is between 0 and 7.
For an invalid bit position, the first three functions should return the register unchanged. GPIO_ReadBit() should return 0xFF to indicate an invalid position; otherwise, it returns 0 or 1.
Your "main()"" should call these functions in sequence and print the register value after each operation.

5. Hints — No complete solution
- Hint 1 — Set a bit
reg | (1U << bitPosition)

- Hint 2 — Clear a bit
reg & ~(1U << bitPosition)

- Hint 3 — Toggle a bit
reg ^ (1U << bitPosition)

- Hint 4 — Read a bit
Use the bit mask with &, then normalize the result to 0 or 1.

- Hint 5 — Validate the bit position before shifting
if (bitPosition >= 8U) {
    // Handle invalid position
}