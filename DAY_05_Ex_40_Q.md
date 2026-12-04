Day 5 — Exercise 40: Bit Count and Parity

Concepts: Bitwise AND, right shift, bit counting, parity and embedded register analysis.

1. Objective
Write a C program to:
- Count the number of set bits (1s).
- Count the number of cleared bits (0s).
- Determine whether the number of set bits is even or odd.
- Calculate the even-parity bit and odd-parity bit.

2. Problem statement
Consider the following 8-bit peripheral status register:
    uint8_t status_reg = 0xB5;

The binary representation of "0xB5" is:
B7      B6      B5      B4      B3      B2      B1      B0  
1       0       1       1       0       1       0       1 

- Set bits = 5 
- Cleared bits = 3 
- Current parity: Odd

3. Programming requirements
Develop the following functions:
    uint8_t CountSetBits(uint8_t data);
    uint8_t CountClearBits(uint8_t data);
    uint8_t CalculateEvenParity(uint8_t data);
    uint8_t CalculateOddParity(uint8_t data);

Conditions:
- Use bitwise operators.
- Use a loop wherever required.
- Do not use compiler-specific built-in bit-counting functions.
- Do not modify the original status register.
- Use stdint.h and stdio.h.

4. Expected output
Status Register  : 0xB5
Set Bits         : 5
Clear Bits       : 3
Current Parity   : ODD
Even Parity Bit  : 1
Odd Parity Bit   : 0

5. Boundary test cases
Input	Set bits	Clear bits	    Even parity bit	    Odd parity bit
0x00	    0	        8	                0	            1
0xFF	    8	        0	                0	            1
0xAA	    4	        4	                0	            1
0x55	    4	        4	                0	            1
0x01	    1	        7	                1	            0
0x80	    1	        7	                1	            0
0xB5	    5	        3	                1	            0

6. Practical embedded applications
Bit counting and parity are useful in:
- UART parity generation and verification.
- Peripheral fault counting.
- GPIO input status analysis.
- Communication data integrity checking.
- Memory error detection.
- Active interrupt flag counting.

7. Hint
    data & 0x01U
Checks whether the least significant bit is set.
    data >>= 1U;
Shifts the next bit into the least significant bit position.