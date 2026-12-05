Day 6 — Exercise 56: Bounded Binary Frame Builder

Concepts: Byte arrays, pointers, serialization, buffer validation, memcpy() and checksum calculation.

1. Objective
Write a C program to construct a binary UART communication frame containing a header, command ID, payload length, payload and checksum without exceeding the destination buffer capacity.

2. Input

#define FRAME_HEADER    (0xAAU)
#define BUFFER_SIZE     (16U)

uint8_t command = 0x01U;

uint8_t payload[] = {0x10U, 0x20U, 0x30U, 0x40U};

uint8_t tx_buffer[BUFFER_SIZE];

- Frame format:
    
   Header | CMD  | Length |            Payload          |   CHK
    [0]     [1]     [2]     [3]     [4]     [5]     [6]     [7]
    AA      01      04      10      20      30      40      A5 
    1B      1B      1B              4 bytes                 1B 

    Total frame length: 8 bytes 
    
Field	        Size	    Value
Header	        1 byte	    0xAA
Command ID	    1 byte	    0x01
Payload length	1 byte	    0x04
Payload	        4 bytes	    10 20 30 40
Checksum	    1 byte	    0xA5

3. Programming requirements
- Implement the following three functions:
uint8_t CalculateChecksum(const uint8_t *data,
                          uint16_t length);

uint16_t BuildFrame(uint8_t *buffer,
                    uint16_t buffer_size,
                    uint8_t command,
                    const uint8_t *payload,
                    uint8_t payload_length);

void PrintFrame(const uint8_t *buffer,
                uint16_t length);
                
Function	                Purpose
CalculateChecksum()	        Calculate an 8-bit additive checksum
BuildFrame()	            Construct the complete binary frame
PrintFrame()	            Display the frame in hexadecimal format

Conditions:
- Use stdint.h, stdio.h and string.h.
- Use memcpy() to copy the payload.
- Calculate the checksum over the command, payload length and payload. Exclude the header.
- Validate buffer capacity before writing any data.
- Return the constructed frame length on success and zero on failure.
- Allow an empty payload.
- Reject NULL pointers, except a NULL payload when its length is zero.
- Assume valid, non-overlapping buffers.

4. Expected output                

Command ID      : 0x01
Payload Length  : 4
Buffer Capacity : 16
Frame Length    : 8
Checksum        : 0xA5
Build Status    : SUCCESS

UART Frame:
AA 01 04 10 20 30 40 A5

5. Boundary test cases
Buffer capacity	    Payload length	    Frame length	Status
    16	                4	                8	        Success
    8	                4	                8	        Success
    7	                4	                0	        Rejected
    4	                0	                4	        Success
    3	                0	                0	        Rejected
    16	                12	                16	        Success
    16	                13	                0	        Rejected

6. Hints
- Calculate required frame length:
frame_length = (uint16_t)payload_length + 4U;

- Assign fixed fields:
buffer[0] = FRAME_HEADER;
buffer[1] = command;
buffer[2] = payload_length;

- Copy a non-empty payload:
memcpy(&buffer[3], payload, payload_length);

- Calculate the additive checksum:
0x01 + 0x04 + 0x10 + 0x20 + 0x30 + 0x40 = 0xA5

Retain only the lowest eight bits if the checksum sum exceeds 255.

- Store the checksum:
buffer[frame_length - 1U] =
    CalculateChecksum(&buffer[1],
                      (uint16_t)payload_length + 2U);
                      
Practical application: 
    UART communication protocols, MCU-to-MCU communication, industrial motor controllers and sensor data transmission.

Note: 
    This exercise uses a custom demonstration protocol with a simple additive checksum. 
    Production protocols may require stronger error detection, such as CRC-16.

7. Key takeaways

Concept	                Purpose
Buffer validation	    Prevent buffer overflow
memcpy()	            Copy binary payload
Checksum	            Detect certain data transmission errors
Return zero	            Indicate frame construction failure
Time complexity	        O(n)
Auxiliary space	        O(1)

Remember: Validate → Construct → Copy → Calculate checksum → Transmit.

This program constructs a simulated UART frame, but does not transmit it through hardware. It assumes accurate buffer capacities and non-overlapping memory regions.

Your task: 
    Write the complete C program implementing all three functions.

