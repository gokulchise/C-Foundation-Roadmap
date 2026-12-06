Day 7 — Exercise 64: Structure Layout and Serialization

Concepts: Structures, memory alignment, padding, endianness and binary serialization.

1. Objective
Write a C program to examine the memory layout of a structure, serialize its members into a byte buffer and deserialize the buffer back into a structure.

2. Input
#define PACKET_SIZE    (7U)

typedef struct
{
    uint8_t  command;
    uint32_t timestamp;
    uint16_t sensor_value;
} Packet_t;

Packet_t tx_packet = {
    0x01U,
    0x12345678U,
    0xABCDU
};

uint8_t buffer[PACKET_SIZE];

Packet_t rx_packet = {0};

3. Visual representation:

    Typical structure memory layout - 12 bytes 
    [0]     [1]     [2]     [3]     [4]     [5]     [6]     [7]     [8]     [9]     [10]    [11] 
    01      PAD     PAD     PAD     78      56      34      12      CD      AB      PAD     PAD 
     Command + padding           |   Timestamp                  | Sensor |
     
     Example: little-endian MCU with four-byte uint32_t alignment. 
              Actual layout is compiler-dependent. 
                                    |
                                Serialization 
                    Exclude padding and use little-endian byte order 
                    
    Serialized by buffer - 7 bytes:
    [0]     [1]     [2]     [3]     [4]     [5]     [6] 
    01      78      56      34      12      CD      AB 
    
    Command = 1 byte, Timestamp = 4 bytes, Sensor value = 2 bytes 
    
4. Programming requirements
- Implement the following functions:

uint8_t SerializePacket(const Packet_t *packet,
                        uint8_t *buffer,
                        uint16_t buffer_size);

uint8_t DeserializePacket(Packet_t *packet,
                          const uint8_t *buffer,
                          uint16_t buffer_size);

void PrintPacket(const Packet_t *packet);

void PrintBuffer(const uint8_t *buffer,
                 uint16_t length);

Function	        Purpose
SerializePacket()	Convert structure members into bytes
DeserializePacket()	Reconstruct structure members from bytes
PrintPacket()	    Display structure members
PrintBuffer()	    Display serialized bytes

Conditions:
- Use sizeof() and offsetof() to examine structure layout.
- Use little-endian byte order for serialization.
- Use bit shifting and bit masking.
- Do not use memcpy() to copy the entire structure or use packed structures.
- Validate NULL pointers and buffer capacity.
- Return 1U on successful serialization or deserialization; otherwise return 0U without modifying the destination.

5. Expected output

Structure Size    : 12 bytes
Command Offset    : 0
Timestamp Offset  : 4
Sensor Offset     : 8

Original Packet:
Command      : 0x01
Timestamp    : 0x12345678
Sensor Value : 0xABCD

Serialization Status : SUCCESS

Serialized Buffer:
01 78 56 34 12 CD AB

Serialized Size : 7 bytes

Deserialization Status : SUCCESS

Reconstructed Packet:
Command      : 0x01
Timestamp    : 0x12345678
Sensor Value : 0xABCD

Structure size and member offsets may differ depending on the target architecture and compiler.

6. Hints
- Find structure member offsets:
#include <stddef.h>

offsetof(Packet_t, timestamp);

- Serialize a 32-bit value:
buffer[1] = (uint8_t)(packet->timestamp & 0xFFU);
buffer[2] = (uint8_t)((packet->timestamp >> 8U) & 0xFFU);
buffer[3] = (uint8_t)((packet->timestamp >> 16U) & 0xFFU);
buffer[4] = (uint8_t)((packet->timestamp >> 24U) & 0xFFU);

- Deserialize a 32-bit value:
packet->timestamp = ((uint32_t)buffer[1]) |
                    ((uint32_t)buffer[2] << 8U) |
                    ((uint32_t)buffer[3] << 16U) |
                    ((uint32_t)buffer[4] << 24U);
                    
7. Boundary test cases
Condition	                    Expected result
Buffer size = 7	                Success
Buffer size = 10	            Success
Buffer size = 6	                Failure
Buffer size = 0	                Failure
NULL packet pointer	            Failure
NULL buffer pointer	            Failure
All members zero	            Seven zero bytes
All members at maximum value	Seven FF bytes

8. Key concepts

Parameter	            Description
Structure padding	    Additional bytes inserted for alignment
Serialization	        Convert structured data into a byte sequence
Deserialization	        Reconstruct structured data from bytes
Endianness	            Byte ordering of multibyte values
Serialized size	        7 bytes
Typical structure size	12 bytes
Padding excluded	    5 bytes in the illustrated layout

9. Raw structure copy vs. serialization

Parameter	                Raw structure copy	    Explicit serialization
Padding bytes	            Included	            Excluded
Byte ordering	            Architecture-dependent	Protocol-defined
Data size	                Compiler-dependent	    Fixed by protocol
Portability	                Limited	                High
Communication suitability	Limited	                Preferred

Practical embedded applications: 
    UART packets, SPI communication, CAN messages, EEPROM storage and MCU-to-MCU communication.

Remember: 
    Never assume that a structure's raw memory layout is identical to its communication protocol format. Explicit serialization ensures consistent byte ordering and eliminates padding from transmitted data.

Your task: 
    Write the complete C program implementing all four functions.
