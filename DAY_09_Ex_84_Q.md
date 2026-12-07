Day 9 — Exercise 84: CRC-8 Packet Integrity

Concepts: CRC, bitwise operations, XOR, bit shifting and communication integrity.

1. Objective
Write a C program to calculate an 8-bit Cyclic Redundancy Check (CRC-8) and validate received UART packets to detect data corruption.

2. CRC configuration
Use the CRC-8/SMBUS algorithm for this exercise.

Parameter	            Value
CRC width	            8 bits
Polynomial	            0x07
Initial value	        0x00
Input reflection	    No
Output reflection	    No
Final XOR	            0x00
Processing order	    MSB first

The polynomial representation is:
            G(x) = x^8 + x^2 + x + 1 

3. Packet format
Replace the additive checksum from Exercise 83 with CRC-8.

    Header      Length      Command         Payload         CRC-8       Footer 
      AA          03           01          10, 20, 30        2C           55 
                |______________________________________|
                         CRC Calculation Area

All values are hexadecimal.

4. Input

#define PACKET_HEADER       (0xAAU)
#define PACKET_FOOTER       (0x55U)
#define MAX_PAYLOAD_SIZE    (8U)
#define CRC8_POLYNOMIAL     (0x07U)

// Valid packet 
uint8_t packet1[] = {
    0xAAU, 0x03U, 0x01U,
    0x10U, 0x20U, 0x30U,
    0x2CU, 0x55U
};

// Corrupted packet 
uint8_t packet2[] = {
    0xAAU, 0x03U, 0x01U,
    0x10U, 0x25U, 0x30U,
    0x2CU, 0x55U
};

5. Programming requirements
- Implement the following functions:
uint8_t CalculateCRC8(const uint8_t *data,
                      uint16_t length);

uint8_t ValidatePacket(const uint8_t *packet,
                       uint16_t length);

Conditions:
- Initialize CRC to 0x00.
- XOR each data byte with the current CRC.
- Process eight bits for every byte using left shifts and XOR.
- Calculate CRC over Length, Command and Payload.
- Validate NULL pointers, packet size, header and footer.
- Return 1U for valid packets and 0U for invalid packets.
- Do not use a CRC lookup table, external CRC library or dynamic memory allocation.

6. Expected output

Packet 1:
Received CRC   : 0x2C
Calculated CRC : 0x2C
Packet Status  : VALID

Packet 2:
Received CRC   : 0x2C
Calculated CRC : 0x6D
Packet Status  : INVALID

Total Valid Packets   : 1
Total Invalid Packets : 1

CRC-8 Validation Status: COMPLETED

7. Hints
- Initialize CRC and XOR each byte:
uint8_t crc = 0x00U;
crc ^= data[i];

- Process each bit:
for (uint8_t bit = 0U; bit < 8U; bit++)
{
    if ((crc & 0x80U) != 0U)
    {
        crc = (uint8_t)((crc << 1U) ^
                        CRC8_POLYNOMIAL);
    }
    else
    {
        crc = (uint8_t)(crc << 1U);
    }
}

- Validate calculated CRC:
calculated_crc = CalculateCRC8(
    &packet[1],
    payload_length + 2U);

Compare the calculated CRC with the received CRC after validating packet boundaries.

8. Test cases
Input data (Hex)	    Expected CRC
03 01 10 20 30	        0x2C
03 01 10 25 30	        0x6D
00 01	                0x07
Empty data	            0x00
ASCII "123456789"	    0xF4

9. Checksum vs. CRC
Parameter	            Additive checksum	        CRC-8
Operation	            Addition	                XOR and bit shifting
Error detection	        Basic	                    Stronger
Burst error detection	Limited	                    Improved
Computational effort	Lower	                    Higher
Result size	            1 byte	                    1 byte

Time complexity: O(n).
Auxiliary space: O(1).

Practical embedded applications: 
    UART, I2C, SMBus, industrial communication, sensor interfaces and MCU-to-MCU communication.

Remember: 
    A checksum uses arithmetic addition, whereas CRC uses polynomial division implemented through bitwise operations. Neither guarantees detection of every possible corruption.

Your task: 
    Write the complete C program implementing CalculateCRC8() and ValidatePacket().

