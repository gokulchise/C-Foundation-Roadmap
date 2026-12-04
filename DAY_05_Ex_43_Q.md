Day 5 — Exercise 43: Endianness and Byte Serialization

Concepts: Endianness, byte ordering, bit masking, bit shifting, serialization, deserialization and embedded communication protocols.

1. Objective
Learn how to:
- Understand little-endian and big-endian byte ordering.
- Extract individual bytes from 16-bit and 32-bit integers.
- Convert multi-byte integers into byte arrays.
- Reconstruct integers from received byte arrays.
- Detect the native endianness of a processor.
- Implement portable serialization for UART, SPI, I2C and CAN communication.

2. What is endianness?
Endianness defines the order in which the bytes of a multi-byte data value are arranged in memory.

Consider a 32-bit variable:
    uint32_t data = 0x12345678U;

32-bit data representation:
    Bits 31-24         Bits 23-16       Bits 15-8       Bits 7-0
        12                  34              56              78
    Byte 3              Byte 2          Byte 1          Byte 0 
    MSB                                                     LSB 

There are two commonly used byte-ordering methods. 

2.1 Little-endian
The least significant byte is stored at the lowest memory address.

Little-endian memory organization:

    0x20000000      0x20000001      0x20000002      0x20000003 
        0x78            0x56            0x34            0x12 
    ----------------------------------------------------------->
                    Increasing memory address 
    Lowest address contains the least significant byte: 0x78

Examples of processors commonly operating in little-endian mode include STM32 Cortex-M, MSP430 and x86/x86-64.

2.2 Big-endian
The most significant byte is stored at the lowest memory address.

Big-endian memory organization:

    0x20000000      0x20000001      0x20000002      0x20000003 
        0x12            0x34            0x56            0x78 
    ------------------------------------------------------------>
                    Increasing memory address 
    Lowest address contains the most significant byte: 0x12 

3. Little-endian vs. Big-endian
Parameter	                Little-endian	        Big-endian
Lowest memory address	        LSB	                    MSB
Highest memory address	        MSB	                    LSB
Data	                        0x12345678	            0x12345678
First byte	                    0x78	                0x12
Second byte	                    0x56	                0x34
Third byte	                    0x34	                0x56
Fourth byte	                    0x12	                0x78
Typical applications	        MCU and CPU memory	    Network protocol fields

Important: Endianness changes the byte representation in memory, not the numerical value itself. It is also different from the order in which individual bits are transmitted.

4. Extracting individual bytes
Consider:
    uint32_t data = 0x12345678U;

Each byte can be extracted using right-shift and masking operations.
    uint8_t byte3 = (uint8_t)((data >> 24U) & 0xFFU);
    uint8_t byte2 = (uint8_t)((data >> 16U) & 0xFFU);
    uint8_t byte1 = (uint8_t)((data >> 8U)  & 0xFFU);
    uint8_t byte0 = (uint8_t)(data & 0xFFU);

Variable	        Bit positions	        Result
byte3	            31–24	                0x12
byte2	            23–16	                0x34
byte1	            15–8	                0x56
byte0	            7–0	                    0x78

5. What is serialization?
Serialization is the process of converting structured data or multi-byte values into a sequence of bytes suitable for transmission or storage.

Deserialization is the reverse process.
                                    32-bit integer 
                                    0x12345678
                                        |
                                    Serialization 
    Buffer[0]       Buffer[1]                       Buffer[2]       Buffer[3] 
        0x12            0x34                            0x56            0x78 
                                        |
                                UART/SPI/I2C/CAN/Memory 
                                        |
                                    Deserialization 
                                        |
                                Reconstructed 32-bit integer 
                                0x12345678 
    Example using big-endian serialization. 

5.1 Little-endian serialization 

uint8_t buffer[4];

buffer[0] = (uint8_t)(data & 0xFFU);
buffer[1] = (uint8_t)((data >> 8U)  & 0xFFU);
buffer[2] = (uint8_t)((data >> 16U) & 0xFFU);
buffer[3] = (uint8_t)((data >> 24U) & 0xFFU);

Result:
buffer[0] = 0x78
buffer[1] = 0x56
buffer[2] = 0x34
buffer[3] = 0x12

5.2 Big-endian serialization
uint8_t buffer[4];

buffer[0] = (uint8_t)((data >> 24U) & 0xFFU);
buffer[1] = (uint8_t)((data >> 16U) & 0xFFU);
buffer[2] = (uint8_t)((data >> 8U)  & 0xFFU);
buffer[3] = (uint8_t)(data & 0xFFU);

Result:
buffer[0] = 0x12
buffer[1] = 0x34
buffer[2] = 0x56
buffer[3] = 0x78

6. What is deserialization?
Deserialization reconstructs the original integer from individual bytes using left-shift and bitwise OR operations.

6.1 Big-endian deserialization
uint32_t data;

data = ((uint32_t)buffer[0] << 24U) |
       ((uint32_t)buffer[1] << 16U) |
       ((uint32_t)buffer[2] << 8U)  |
       ((uint32_t)buffer[3]);

6.2 Little-endian deserialization
uint32_t data;

data = ((uint32_t)buffer[0])        |
       ((uint32_t)buffer[1] << 8U)  |
       ((uint32_t)buffer[2] << 16U) |
       ((uint32_t)buffer[3] << 24U);

6.3 Why is typecasting important?
Consider this incorrect implementation:
    data = buffer[0] << 24U;

Depending on the MCU architecture and integer promotions, this can cause undefined behavior.
The correct implementation is:
    data = (uint32_t)buffer[0] << 24U;

- Always widen the operand to the required unsigned integer type before performing a large left shift.
- This is especially important when writing portable code for both 16-bit MCUs, such as MSP430, and 32-bit MCUs, such as STM32.

7. Exercise — Problem statement
Consider the following 32-bit variable:
uint32_t data = 0x12345678U;

uint8_t little_endian_buffer[4];
uint8_t big_endian_buffer[4];

Develop the following six functions:
void SerializeLittleEndian(uint32_t data,
                           uint8_t buffer[4]);

void SerializeBigEndian(uint32_t data,
                        uint8_t buffer[4]);

uint32_t DeserializeLittleEndian(
                         const uint8_t buffer[4]);

uint32_t DeserializeBigEndian(
                         const uint8_t buffer[4]);

uint32_t SwapBytes32(uint32_t data);

uint8_t IsLittleEndian(void);


Function	                                Responsibility
SerializeLittleEndian()	                    Convert integer to little-endian byte array
SerializeBigEndian()	                    Convert integer to big-endian byte array
DeserializeLittleEndian()	                Reconstruct integer from little-endian bytes
DeserializeBigEndian()	                    Reconstruct integer from big-endian bytes
SwapBytes32()	                            Reverse the order of all four bytes
IsLittleEndian()	                        Detect the native processor byte order

Programming requirements
- Use "stdint.h and stdio.h".
- Use fixed-width integer data types.
- Use bitwise operators for serialization and deserialization.
- Use pointers or arrays for transferring byte buffers.
- Use "const" for read-only input buffers.
- Do not use compiler-specific byte-swapping functions.
- Ensure serialization works independently of native processor endianness.
- Avoid undefined behavior during bit shifting.
- Preserve the original input value.
- Assume that callers provide valid buffers containing at least four bytes.

9. Expected output
For a little-endian processor:
Original Data          : 0x12345678

Little Endian Buffer   : 78 56 34 12
Big Endian Buffer      : 12 34 56 78

Deserialized LE Data   : 0x12345678
Deserialized BE Data   : 0x12345678

Byte Swapped Data      : 0x78563412

System Endianness      : LITTLE ENDIAN

LE Verification        : PASS
BE Verification        : PASS

On a big-endian processor, only the system endianness detection result should differ. The explicitly serialized buffers should remain identical.

10. Boundary test cases
Original data	Little-endian buffer	Big-endian buffer	Byte-swapped data
0x00000000	    00 00 00 00	            00 00 00 00	        0x00000000
0xFFFFFFFF	    FF FF FF FF	            FF FF FF FF	        0xFFFFFFFF
0x12345678	    78 56 34 12	            12 34 56 78	        0x78563412
0x00000001	    01 00 00 00	            00 00 00 01	        0x01000000
0x80000000	    00 00 00 80	            80 00 00 00	        0x00000080
0xAABBCCDD	    DD CC BB AA	            AA BB CC DD	        0xDDCCBBAA
0x01020304	    04 03 02 01	            01 02 03 04	        0x04030201
0xDEADBEEF	    EF BE AD DE	            DE AD BE EF	        0xEFBEADDE


11. Practical embedded application — UART motor controller
Consider an industrial motor controller transmitting a 32-bit motor step count to another MCU.
    uint32_t motor_step_count = 100000U;

Hexadecimal representation:
    100000 = 0x000186A0

Assume the UART protocol specifies big-endian byte ordering.

                                Transmitter MCU 
                        Motor step count = 100,000 (0x000186A0)
                                        |   
                                SerializeBigEndian()
                Byte 0      Byte 1      Byte 2      Byte 3 
                00          01          86          A0 
                                        |
                        UART transmission - 4 payload bytes
                                        |
                                DeserializeBigEndian() 
                                        |
                        Receiver MCU -> 100,000 (0x1000186A0) 

Correct BE decoding = 100,000 
Incorrect LE decoding = 2,693,136,640 

This demonstrates why both transmitter and receiver must follow the same protocol-defined byte ordering, regardless of their native processor endianness.

13. Practical applications in embedded firmware

Application	                    Purpose
UART	                        Serialize multi-byte parameters
SPI	                            Transfer sensor and configuration data
I2C	                            Reconstruct multi-byte sensor registers
CAN	                            Encode and decode payload signals
Modbus	                        Handle register byte ordering
EEPROM	                        Store multi-byte configuration values
Flash memory	                Store portable data records
Ethernet	                    Handle network byte order
Bootloader	                    Decode firmware packet fields
Data logging	                Maintain consistent binary file formats
MCU-to-MCU communication	    Exchange data across different architectures

14. Common programming mistakes

Mistake	                                    Consequence
Ignoring byte ordering	                    Incorrect reconstructed value
Shifting without widening the operand	    Potential undefined behavior
Using signed integers for bit operations	Sign-related problems
Mixing serialization formats	            Communication data corruption
Accessing an invalid buffer	                Undefined behavior
Assuming all processors are little-endian	Non-portable firmware
Transmitting raw structures	                Padding and byte-order compatibility issues
Confusing bit order with byte order	        Incorrect protocol implementation

15. Interview questions
1. What is endianness?
2. What is the difference between little-endian and big-endian?
3. What is serialization and deserialization?
4. How do you extract individual bytes from a 32-bit integer?
5. Why is 0xFFU used as a byte mask?
6. Why must we cast an 8-bit value to uint32_t before shifting it by 24 bits?
7. How can you detect processor endianness at runtime?
8. What happens when transmitter and receiver byte orders differ?
9. What is the difference between byte swapping and bit rotation?
10. Why should you avoid directly transmitting a C structure over UART?
11. Does endianness affect an individual 8-bit variable?
12. How can serialization make firmware platform-independent?

16. Key takeaways
Operation	                        Implementation
Extract byte 0	                    data & 0xFFU
Extract byte 1	                    (data >> 8U) & 0xFFU
Extract byte 2	                    (data >> 16U) & 0xFFU
Extract byte 3	                    (data >> 24U) & 0xFFU
Little-endian	                    Least significant byte first
Big-endian	                        Most significant byte first
Serialization	                    Integer to byte array
Deserialization	                    Byte array to integer
Safe left shift	                    Cast to unsigned target width before shifting
Time complexity (32-bit value)	    O(1)
Space complexity (32-bit value)	    O(1)