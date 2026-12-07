Day 9 — Exercise 82: Binary Packet Parser

Concepts: UART communication, byte buffers, packet framing, state machines and boundary validation.

1. Objective
Write a C program to receive binary UART data byte by byte, identify complete packets and extract their command ID and payload.

2. Packet format

    Header  Length  Command     Payload     Footer 
    0xAA    0x03    0x01       10, 20, 30   0x55

All byte values are represented in hexadecimal. 

Field	        Size	        Description
Header	        1 byte	        0xAA — Start of packet
Length	        1 byte	        Number of payload bytes
Command	        1 byte	        Command ID
Payload	        0–8 bytes	    Actual data
Footer	        1 byte	        0x55 — End of packet

3. Input

#define PACKET_HEADER       (0xAAU)
#define PACKET_FOOTER       (0x55U)
#define MAX_PAYLOAD_SIZE    (8U)

uint8_t uart_data[] = {
    // Noise bytes 
    0x12U, 0x34U,

    // Valid packet 1 
    0xAAU, 0x03U, 0x01U,
    0x10U, 0x20U, 0x30U, 0x55U,

    // Valid packet 2 
    0xAAU, 0x02U, 0x02U,
    0x40U, 0x50U, 0x55U,

    // Invalid footer 
    0xAAU, 0x01U, 0x03U,
    0x60U, 0x99U
};

4. Parser state machine

                        WAIT_HEADER (Wait for 0xAA) 
                                |
                        WAIT_LENGTH (Read and validated payload length)
                                |
                        WAIT_COMMAND (Store command ID) 
                                |
                        WAIT_PAYLOAD (Collect the specified number of bytes)
                                |
                        WAIT_FOOTER (Validate 0x55) 
                                |
                        PROCESS PACKET (Extract command and payload)

After processing or rejecting a packet, return to WAIT_HEADER. Skip WAIT_PAYLOAD when length is zero.

5. Programming requirements
- Implement the following functions:
void UART_ReceiveByte(uint8_t received_byte);

void ProcessPacket(uint8_t command,
                   const uint8_t *payload,
                   uint8_t length);

Conditions:
- Use "enum" and "switch-case" for parser states.
- Ignore noise bytes before the header.
- Reject payload lengths greater than 8.
- Support zero-length payloads.
- Validate the footer before processing.
- Prevent buffer overflow.
- Maintain valid and invalid packet counters.
- Reset the parser after completion or error.
- Do not use dynamic memory allocation.

6. Expected output

Valid Packet Received
Command ID     : 0x01
Payload Length : 3
Payload Data   : 10 20 30

Valid Packet Received
Command ID     : 0x02
Payload Length : 2
Payload Data   : 40 50

Invalid Packet: Incorrect Footer

Total Valid Packets   : 2
Total Invalid Packets : 1

Binary Packet Parser Status: COMPLETED

7. Hints
- Define parser states:
typedef enum
{
    WAIT_HEADER,
    WAIT_LENGTH,
    WAIT_COMMAND,
    WAIT_PAYLOAD,
    WAIT_FOOTER
} ParserState_t;

- Maintain packet information:
static ParserState_t state = WAIT_HEADER;

static uint8_t payload[MAX_PAYLOAD_SIZE];
static uint8_t payload_length = 0U;
static uint8_t payload_index = 0U;
static uint8_t command_id = 0U;

- Store payload bytes:
payload[payload_index++] = received_byte;

if (payload_index == payload_length)
{
    state = WAIT_FOOTER;
}

- Validate the footer:
if (received_byte == PACKET_FOOTER)
{
    ProcessPacket(command_id,
                  payload,
                  payload_length);
}

8. Boundary test cases
Condition	                            Expected result
Noise before header	                    Ignore
Payload length = 0	                    Accept
Payload length = 8	                    Accept
Payload length = 9	                    Reject
Incorrect footer	                    Reject
Incomplete packet	                    Wait for remaining bytes
Consecutive valid packets	            Process independently
Header/footer value inside payload	    Treat as payload data

Time complexity: O(1) per received byte, excluding packet processing.
Payload buffer memory: 8 bytes.

Practical embedded applications: 
    UART binary protocols, industrial communication, motor controllers, sensor modules and MCU-to-MCU communication.

Remember: 
    Header → Length → Command → Payload → Footer → Process.

This exercise uses a simplified protocol without checksum or timeout protection. These mechanisms will be covered in upcoming exercises.
