Day 6 — Exercise 55: memset and Byte Initialization

Concepts: Memory initialization, byte buffers, pointers and standard C library functions.

1. Objective
Write a C program to initialize, clear and partially update memory buffers using the memset() function.

2. Input
uint8_t buffer[8] = {
    0x10, 0x20, 0x30, 0x40,
    0x50, 0x60, 0x70, 0x80
};

uint16_t data[4];

3. Programming requirements
Perform the following operations sequentially:

Operation	                Requirement
Clear buffer	            Set all eight bytes to 0x00
Initialize buffer	        Set all eight bytes to 0xFF
Partial initialization	    Set indices 2–5 to 0xAA
16-bit initialization	    Apply memset() with value 0x01 to data

- Original buffer: 
    [0] [1] [2] [3] [4] [5] [6] [7] 
    10  20  30  40  50  60  70  80 
- After clearing:
    [0] [1] [2] [3] [4] [5] [6] [7] 
    00  00  00  00  00  00  00  00 
- After initialization: 
    [0] [1] [2] [3] [4] [5] [6] [7] 
    FF  FF  FF  FF  FF  FF  FF  FF 
- After partial initialization:
    [0] [1] [2] [3] [4] [5] [6] [7] 
    FF  FF  AA  AA  AA  AA  FF  FF 
            --------------
            
Conditions:
- Use stdio.h, stdint.h and string.h.
- Use memset() for all initialization operations.
- Use a loop only for displaying array elements.
- Do not access memory outside the buffer.
- Use sizeof() wherever appropriate.

4. Expected output

Original Buffer:
10 20 30 40 50 60 70 80

After Clearing:
00 00 00 00 00 00 00 00

After Initialization:
FF FF FF FF FF FF FF FF

After Partial Initialization:
FF FF AA AA AA AA FF FF

16-bit Array:
0101 0101 0101 0101

16-bit Decimal Values:
257 257 257 257

5. Hints
- Function syntax:
void *memset(void *ptr, int value, size_t n);

- Clear the entire buffer:
memset(buffer, 0x00, sizeof(buffer));

- Initialize part of the buffer:
memset(buffer + 2U, 0xAA, 4U);

- Initialize the 16-bit array:
memset(data, 0x01, sizeof(data));

6. Important concept
- memset() initializes individual bytes, not individual array elements.

    memset(data, 0x01, sizeof(data));
    
    data[0]     data[1]     data[2]     data[3] 
    01  01      01  01      01  01      01  01 
        |           |           |           | 
    0x0101      0x0101      0x0101      0x0101 
    257         257         257         257 
    
    Therefore, "memset(data, 1, sizeof(data))" produces "257" in each "16-bit" element, not '1'.
    
Practical application: 
    UART buffer clearing, DMA buffer initialization, structure initialization and communication packet preparation.


7. Key takeaways
Operation	                Implementation
Clear memory	            memset(buffer, 0, sizeof(buffer))
Initialize memory	        memset(buffer, 0xFF, sizeof(buffer))
Partial initialization	    memset(buffer + 2, 0xAA, 4)
Initialization unit	        Individual byte
Time complexity	            O(n)

Remember: memset() performs byte-wise initialization, not element-wise initialization. Always verify the destination capacity before writing.

Your task: 
    Write the complete C program demonstrating all four memory initialization operations.
