Day 5 — Exercise 42: Pack and Unpack Two Nibbles

Concepts: Bit masking, bit shifting, bitwise OR, data packing, data extraction and memory optimization.

1. Objective
Learn how to:
- Combine two 4-bit values into a single 8-bit variable.
- Extract the upper and lower nibbles from an 8-bit variable.
- Mask unwanted bits during data packing.
- Optimize memory and communication bandwidth.
- Understand register field manipulation in embedded systems.

2. What is a nibble?
A nibble is a group of four bits. An 8-bit byte contains two nibbles.

     Upper nibble        Lower nibble 
    B7  B6  B5  B4  |   B3  B2  B1  B0
    1   0   1   0   |   0   1   0   1 
       0x0A = 10    |      0x05 = 5 
    |_______________|________________|
        Complete byte = 0xA5 

Data unit	    Number of bits	    Unsigned range
Bit	                1	                0–1
Nibble	            4	                0–15
Byte	            8	                0–255
16-bit word	        16	                0–65,535
32-bit word	        32	                0–4,294,967,295

3. Packing two nibbles
Consider the following two variables:
    uint8_t high_nibble = 0x0AU;
    uint8_t low_nibble  = 0x05U;

We need to combine these two values into a single byte.
- Step 1 — Shift the upper nibble
    high_nibble << 4U

- Step 2 — Mask the lower nibble
    low_nibble & 0x0FU

- Step 3 — Combine using bitwise OR
    ((high_nibble & 0x0FU) << 4U) | (low_nibble & 0x0FU)

General formula:
    packed_data = (uint8_t)(((high & 0x0FU) << 4U) | (low & 0x0FU));

4. Unpacking two nibbles
Consider the packed byte:
    uint8_t packed_data = 0xA5U;

4.1 Extract the upper nibble
    high_nibble = (packed_data >> 4U) & 0x0FU;

For an unsigned 8-bit input, shifting right by four already removes the lower nibble. The additional mask is optional but makes the intended field width explicit.

4.2 Extract the lower nibble
    low_nibble = packed_data & 0x0FU;

6. Exercise — Problem statement
Consider the following input variables:
    uint8_t high_nibble = 0x0AU;
    uint8_t low_nibble  = 0x05U;

Develop the following five functions:
    uint8_t PackNibbles(uint8_t high, uint8_t low);
    uint8_t ExtractHighNibble(uint8_t data);
    uint8_t ExtractLowNibble(uint8_t data);
    uint8_t SwapNibbles(uint8_t data);
    uint8_t IsValidNibble(uint8_t data);

Function	                Responsibility
PackNibbles()	            Combine two nibbles into a byte
ExtractHighNibble()	        Extract bits B7–B4
ExtractLowNibble()	        Extract bits B3–B0
SwapNibbles()	            Exchange the upper and lower nibbles
IsValidNibble()	            Return 1 for values from 0–15; otherwise return 0

Programming requirements
- Use "stdint.h and stdio.h".
- Use fixed-width unsigned integer types.
- Use bitwise operators for packing and extraction.
- Do not use loops.
- Do not modify the original input variables.
- Mask unwanted bits when packing.
- Implement nibble swapping using bitwise operations.
- Validate inputs independently of packing.

7. Expected output
High Nibble          : 0x0A
Low Nibble           : 0x05

High Nibble Valid    : YES
Low Nibble Valid     : YES

Packed Data          : 0xA5

Extracted High       : 0x0A
Extracted Low        : 0x05

Swapped Nibbles      : 0x5A

8. Boundary test cases
High input	Low input	Packed data	    Swapped data	Both valid?
0x00	    0x00	    0x00	        0x00	        Yes
0x0F	    0x0F	    0xFF	        0xFF	        Yes
0x0A	    0x05	    0xA5	        0x5A	        Yes
0x01	    0x08	    0x18	        0x81	        Yes
0x0F	    0x00	    0xF0	        0x0F	        Yes
0x00	    0x0F	    0x0F	        0xF0	        Yes
0xAB	    0xCD	    0xBD	        0xDB	        No
0xFF	    0xFF	    0xFF	        0xFF	        No
0x10	    0x05	    0x05	        0x50	        No

For this exercise, PackNibbles() deliberately retains only the lowest four bits of each input, even when an input is invalid. Validation is performed separately. In production firmware, invalid inputs may instead need to be rejected.

9. Programming hints
- Hint 1 — Nibble mask
    #define NIBBLE_MASK     (0x0FU)
    #define NIBBLE_SHIFT    (4U)

- Hint 2 — Swap nibbles
    (data << 4U) | (data >> 4U)
Convert the result back to uint8_t.

- Hint 3 — Validate a nibble
Check whether any of the upper four bits are set.
    (data & 0xF0U) == 0U
If the condition is true, the value is a valid nibble.

10. Practical embedded application — UART communication
Consider an industrial motor controller that needs to transmit two parameters to another microcontroller.

Parameter	            Required bits	Value
Motor operating mode	4 bits	        0x03
Motor fault code	    4 bits	        x07

Instead of transmitting two separate payload bytes, both parameters can be packed into a single byte.

                            Transmitter MCU 
                Motor mode : 0x03       Fault code : 0x07 
                                    |
                            PackNibbles() 
                            0011 0111 = 0x37 
                                    |   UART: 1 byte 
                                    |
                            Receiver MCU - Unpack 
                Motor mode : 0x03       Fault code : 0x07 

Communication payload comparison:
    - Without packing   : 2 bytes 
    - With packing      : 1 bytes
    - Payload reduction : 50 % 
    - Information preserved : 100 % 

This technique is particularly useful in industrial embedded firmware when multiple small parameters must be transmitted through UART, SPI, I2C, CAN or other communication interfaces.

11. Other practical applications
Application	                    Purpose
Peripheral registers	        Store multiple configuration fields
UART protocols	                Reduce communication payload
Packed BCD	                    Store two decimal digits in one byte
EEPROM storage	                Reduce storage requirements
Industrial automation	        Combine operating mode and fault codes
Sensor interfaces	            Extract individual register fields
CAN communication	            Pack multiple small signals into frames
LCD interfaces	                Handle upper and lower 4-bit transfers

12. Interview questions
1. What is the difference between a nibble and a byte?
2. Why is the mask 0x0F used for nibble extraction?
3. Why is the upper nibble shifted by four bits?
4. Why is bitwise OR used instead of AND for packing?
5. What happens if an input value is greater than 15?
6. How can you swap two nibbles without using a temporary variable?
7. How can you pack four nibbles into a 16-bit variable?
8. What is the difference between packed BCD and ordinary hexadecimal data?
9. Is nibble swapping the same as endianness conversion?
10. How does data packing improve embedded communication efficiency?

13. Key takeaways
Operation	                Expression
Nibble mask	                0x0FU
Upper nibble mask	        0xF0U
Pack two nibbles	        ((high & 0x0FU) << 4U) \| (low & 0x0FU)
Extract upper nibble	    (data >> 4U) & 0x0FU
Extract lower nibble	    data & 0x0FU
Swap nibbles	            (uint8_t)((data << 4U) \| (data >> 4U))
Validate nibble	            (data & 0xF0U) == 0U
Time complexity	            O(1)
Space complexity	        O(1)