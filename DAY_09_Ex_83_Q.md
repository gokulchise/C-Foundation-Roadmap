Day 9 — Exercise 83: Checksum Validation

Concepts: Binary protocols, checksum calculation, data integrity, unsigned arithmetic and packet validation.

1. Objective
Write a C program to calculate an 8-bit additive checksum and validate received UART packets to detect data corruption.

2. Packet format
Extend the binary packet format from Exercise 82 by adding a checksum byte.

    Header  Length  Command     Payload     Checksum    Footer 
    AA      03      01          10, 20, 30     64         55

All values are hexadecimal. The checksum covers Length, Command and Payload fields.

3. Input

#define PACKET_HEADER       (0xAAU)
#define PACKET_FOOTER       (0x55U)
#define MAX_PAYLOAD_SIZE    (8U)

// Valid packet 
uint8_t packet1[] = {
    0xAAU, 0x03U, 0x01U,
    0x10U, 0x20U, 0x30U,
    0x64U, 0x55U
};

// Corrupted packet 
uint8_t packet2[] = {
    0xAAU, 0x03U, 0x01U,
    0x10U, 0x25U, 0x30U,
    0x64U, 0x55U
};

4. Checksum calculation

        Checksum = (Σ DataBytes) mod 256 

        - Valid packet:
            03 + 01 + 10 + 20 + 30 
            0x03 + 0x01 + 0x10 + 0x20 + 0x30 = 0x64 
            - Calculated checksum = 0x64 
            - Received checksum = 0x64          -> Checksum matches - Packet accepted.

        - Corrupted packet:
            03 + 01 + 10 + 25 + 30 
            0x03 + 0x01 + 0x10 + 0x25 + 0x30 = 0x69 
            -Calculated checksum = 0x69 
            - Received checksum = 0x64          -> Checksum mismatch - Packet rejected. 

5. Programming requirements
- Implement the following functions:
uint8_t CalculateChecksum(const uint8_t *data,
                          uint16_t length);

uint8_t ValidatePacket(const uint8_t *packet,
                       uint16_t length);

Conditions:
- Validate NULL pointers, header and footer.
- Validate payload length and total packet size.
- Calculate the checksum using Length, Command and Payload.
- Retain only the lower eight bits of the sum.
- Return 1U for a valid packet and 0U for an invalid packet.
- Maintain valid and invalid packet counters.
- Do not use dynamic memory allocation.

6. Expected output

Packet 1:
Received Checksum   : 0x64
Calculated Checksum : 0x64
Packet Status       : VALID

Packet 2:
Received Checksum   : 0x64
Calculated Checksum : 0x69
Packet Status       : INVALID

Total Valid Packets   : 1
Total Invalid Packets : 1

Checksum Validation Status: COMPLETED

7. Hints
- Calculate checksum:
uint32_t sum = 0U;

for (uint16_t i = 0U; i < length; i++)
{
    sum += data[i];
}

return (uint8_t)(sum & 0xFFU);

- Validate total packet size:
expected_length = payload_length + 5U;

- Calculate checksum from packet:
calculated_checksum = CalculateChecksum(
    &packet[1],
    payload_length + 2U);

- Compare checksums:
if (calculated_checksum == received_checksum)
{
    return 1U;
}

Validate all packet boundaries before accessing these fields.

8. Boundary test cases
Condition	                                    Expected result
Correct checksum	                            Valid
Incorrect checksum	                            Invalid
Corrupted payload	                            Invalid if checksum differs
Incorrect header/footer	                        Invalid
Zero-length payload with correct checksum	    Valid
Payload length greater than 8	                Invalid
Incorrect packet size	                        Invalid
NULL pointer	                                Invalid

Time complexity: O(n).
Auxiliary space: O(1).

Practical embedded applications: 
    UART protocols, MCU-to-MCU communication, motor controllers, sensor modules and industrial communication.

Remember: 
    A checksum helps detect data corruption, but cannot detect every possible error. CRC provides stronger error detection.

6. Key takeaways
Parameter	                Description
Checksum type	            8-bit additive
Checksum size	            1 byte
Checksum range	            0–255
Minimum packet size	        5 bytes
Maximum packet size	        13 bytes
Time complexity	            O(n)
Auxiliary space	            O(1)
Dynamic allocation	        Not required

Your task: 
    Write the complete C program implementing CalculateChecksum() and ValidatePacket().
