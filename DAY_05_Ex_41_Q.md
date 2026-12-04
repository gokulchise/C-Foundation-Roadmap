Day 5 — Exercise 41: Bit Rotation (ROL and ROR)

Concepts: Bitwise operations, circular shifting, bit masking and fixed-width integers.

1. Objective
Learn how to rotate the bits of an 8-bit variable without losing any bits during the shifting operation.

You will implement two operations:
- ROL (Rotate Left): The most significant bit (MSB) moves to the least significant bit (LSB) position.
- ROR (Rotate Right): The least significant bit (LSB) moves to the most significant bit (MSB) position.

2. Shift vs. Rotation
Consider the following variable:
    uint8_t data = 0xB5U;

Binary representation: 10110101

Original data:                                          0xB5 
B7      B6      B5      B4      B3      B2      B1      B0 
1       0       1       1       0       1       0       1 

Left shift by 1:                                        0x6A 
0       1       1       0       1       0       1       0 

Ratate left by 1:                                       0x6B
0       1       1       0       1       0       1       1 

Right shift by 1:                                       0x5A
0       1       0       1       1       0       1       0 

Rotate right by 1:                                      0xDA 
1       1       0       1       1       0       1       0

Parameter	            Bit shifting	                    Bit rotation
Bit preservation	    Bits may be lost	                All bits preserved
Vacant positions	    Zero-filled for unsigned values	    Filled with displaced bits
Circular operation	    No	                                Yes
Reversible	            Not always	                        Yes
Operators	            <<, >>	                            Combination of <<, >>, \|

3. Working principle
3.1 Rotate Left (ROL)
                        MSB Wraps around to LSB
    ________________________________________________________________
    |                                                               |
    B7      B6      B5      B4      B3      B2      B1      B0      |
    1       0       1       1       0       1       0       1       |
      ______|  _____|   ____|   ____|   ____|  _____|  _____|       | 
    0|      1 |      1 |     0 |     1 |    0 |     1 |     1 ______| 

Result: 0x6B

Expression:
    (data << 1U) | (data >> 7U)

The result must be converted back to uint8_t to retain only eight bits.


3.2 Rotate Right (ROR)

                    LSB wraps around to MSB
_____________________________________________________________
|                                                            |
|    B7      B6      B5      B4      B3      B2      B1      B0 
|    1       0       1       1       0       1       0       1 
|
|___ 1       1       0       1       1       0       1       0 

Result: 0xDA

Expression:
    (data >> 1U) | (data << 7U)


5. Exercise — Problem statement
Consider the following inputs:
    uint8_t data = 0xB5U;
    uint8_t positions = 3U;

Develop the following four functions:
    uint8_t RotateLeftOneBit(uint8_t data);
    uint8_t RotateRightOneBit(uint8_t data);
    uint8_t RotateLeft(uint8_t data, uint8_t positions);
    uint8_t RotateRight(uint8_t data, uint8_t positions);

Programming requirements
- Use bitwise operators.
- Use fixed-width integer data types.
- Preserve the original input data.
- Support rotation by multiple positions.
- Handle rotation positions greater than or equal to eight.
- Handle zero rotation safely.
- Do not use compiler-specific rotation functions.
- Implement multiple-position rotation without using a loop.

6. Expected output

Original Data       : 0xB5
Rotation Positions  : 3

Rotate Left  (1 Bit): 0x6B
Rotate Right (1 Bit): 0xDA

Rotate Left  (3 Bit): 0xAD
Rotate Right (3 Bit): 0xB6

7. Boundary test cases
Input	Positions	ROL	    ROR
0x00	    1	    0x00	0x00
0xFF	    1	    0xFF	0xFF
0x01	    1	    0x02	0x80
0x80	    1	    0x01	0x40
0xAA	    1	    0x55	0x55
0xB5	    0	    0xB5	0xB5
0xB5	    3	    0xAD	0xB6
0xB5	    4	    0x5B	0x5B
0xB5	    8	    0xB5	0xB5
0xB5	    9	    0x6B	0xDA
0xB5	    16	    0xB5	0xB5

8. Hints
- Hint 1 — General rotation expressions
Rotate left:
    (data << positions) | (data >> (8U - positions))

Rotate right:
    (data >> positions) | (data << (8U - positions))

Convert the final result to "uint8_t". Normalize the rotation count before evaluating these expressions.

- Hint 2 — Normalize rotation positions
    positions %= 8U;

Alternatively, since eight is a power of two:
    positions &= 0x07U;

Requested positions	    Effective positions
        3	                    3
        8	                    0
        9	                    1
        16	                    0
        19	                    3

- Hint 3 — Handle zero rotation
    if (positions == 0U)
    {
        return data;
    }
Handling zero separately is a robust practice, particularly when extending the algorithm to 16-bit and 32-bit rotation functions, 
where shifting by the full width of the promoted operand can cause undefined behavior.

9. Practical embedded applications
Application	                    Purpose
LED chaser	                    Circular LED sequencing
Industrial automation	        Cyclic output patterns
Communication protocols	        Data rearrangement
Cryptography	                Bit mixing
Circular bitmaps	            Repeating bit patterns
CPU instruction sets	        Efficient register rotation
Hashing algorithms	            Bit distribution

Practical example — Circular LED chaser
8-bit GPIO LED chaser:
    LED7    LED6    LED5    LED4    LED3    LED2    LED1    LED0 
    0       0       0       0       0       0       0       1 
GPIO register: 0x01 (00000001)

In a microcontroller-based LED chaser, rotation allows the active LED to continuously move between output pins without losing the active bit.

10. Interview questions
Try answering these after completing the program.
No.	Question
1	What is the difference between bit shifting and bit rotation?
2	Why is the OR operator required in bit rotation?
3	What happens when an 8-bit value is rotated eight times?
4	Why do we normalize rotation positions?
5	Can bit rotation change the number of set bits?
6	How would you implement rotation for a 32-bit register?
7	Is bit rotation a reversible operation?
8	Does standard C provide a dedicated bit rotation operator?