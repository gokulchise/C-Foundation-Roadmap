
#include <stdio.h>
#include <stdint.h>

#define PACKET_HEADER       (0xAAU)
#define PACKET_FOOTER       (0x55U)
#define MAX_PAYLOAD_SIZE    (8U)

/* Define parser states */
typedef enum
{
    WAIT_HEADER,
    WAIT_LENGTH,
    WAIT_COMMAND,
    WAIT_PAYLOAD,
    WAIT_FOOTER
} ParserState_t;

/* Parser variables */
static ParserState_t state = WAIT_HEADER;

static uint8_t payload[MAX_PAYLOAD_SIZE];
static uint8_t payload_length = 0U;
static uint8_t payload_index = 0U;
static uint8_t command_id = 0U;

/* Packet counters */
static uint32_t valid_count = 0U;
static uint32_t invalid_count = 0U;

/* Reset packet parser */
void ResetParser(void)
{
    state = WAIT_HEADER;
    payload_length = 0U;
    payload_index = 0U;
    command_id = 0U;
}

/* Process valid packet */
void ProcessPacket(uint8_t command,
                   const uint8_t *payload,
                   uint8_t length)
{
    printf("Valid Packet Received\n");

    printf("Command ID     : 0x%02X\n",
           (unsigned int)command);

    printf("Payload Length : %u\n",
           (unsigned int)length);

    printf("Payload Data   : ");

    for (uint8_t i = 0U; i < length; i++)
    {
        printf("%02X ", (unsigned int)payload[i]);
    }

    printf("\n\n");
}

/* Receive and parse each UART byte */
void UART_ReceiveByte(uint8_t received_byte)
{
    switch (state)
    {
        case WAIT_HEADER:

            if (received_byte == PACKET_HEADER)
            {
                state = WAIT_LENGTH;
            }
            break;

        case WAIT_LENGTH:

            if (received_byte <= MAX_PAYLOAD_SIZE)
            {
                payload_length = received_byte;
                payload_index = 0U;

                state = WAIT_COMMAND;
            }
            else
            {
                invalid_count++;

                printf("Invalid Packet: Incorrect Length\n\n");

                ResetParser();
            }
            break;

        case WAIT_COMMAND:

            command_id = received_byte;

            if (payload_length == 0U)
            {
                state = WAIT_FOOTER;
            }
            else
            {
                state = WAIT_PAYLOAD;
            }
            break;

        case WAIT_PAYLOAD:

            /* Validate buffer index */
            if (payload_index < payload_length &&
                payload_index < MAX_PAYLOAD_SIZE)
            {
                payload[payload_index++] = received_byte;

                if (payload_index == payload_length)
                {
                    state = WAIT_FOOTER;
                }
            }
            else
            {
                invalid_count++;

                printf("Invalid Packet: Buffer Overflow\n\n");

                ResetParser();
            }
            break;

        case WAIT_FOOTER:

            if (received_byte == PACKET_FOOTER)
            {
                valid_count++;

                ProcessPacket(command_id,
                              payload,
                              payload_length);
            }
            else
            {
                invalid_count++;

                printf("Invalid Packet: Incorrect Footer\n\n");
            }

            ResetParser();
            break;

        default:

            ResetParser();
            break;
    }
}

/* Main function */
int main(void)
{
    uint8_t uart_data[] = {
        /* Noise bytes */
        0x12U, 0x34U,

        /* Valid packet 1 */
        0xAAU, 0x03U, 0x01U,
        0x10U, 0x20U, 0x30U, 0x55U,

        /* Valid packet 2 */
        0xAAU, 0x02U, 0x02U,
        0x40U, 0x50U, 0x55U,

        /* Invalid footer */
        0xAAU, 0x01U, 0x03U,
        0x60U, 0x99U
    };

    uint16_t length = sizeof(uart_data) /
                      sizeof(uart_data[0]);

    /* Simulate UART reception */
    for (uint16_t i = 0U; i < length; i++)
    {
        UART_ReceiveByte(uart_data[i]);
    }

    printf("Total Valid Packets   : %lu\n",
           (unsigned long)valid_count);

    printf("Total Invalid Packets : %lu\n",
           (unsigned long)invalid_count);

    printf("\nBinary Packet Parser Status: COMPLETED\n");

    return 0;
}
