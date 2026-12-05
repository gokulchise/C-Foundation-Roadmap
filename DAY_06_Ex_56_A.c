
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define FRAME_HEADER      (0xAAU)
#define BUFFER_SIZE       (16U)
#define FRAME_OVERHEAD    (4U)

/* Calculate 8-bit additive checksum */
uint8_t CalculateChecksum(const uint8_t *data,
                          uint16_t length)
{
    uint32_t sum = 0U;

    if (data == NULL)
    {
        return 0U;
    }

    for (uint16_t i = 0U; i < length; i++)
    {
        sum += data[i];
    }

    return (uint8_t)(sum & 0xFFU);
}

/* Construct a binary communication frame */
uint16_t BuildFrame(uint8_t *buffer,
                    uint16_t buffer_size,
                    uint8_t command,
                    const uint8_t *payload,
                    uint8_t payload_length)
{
    uint16_t frame_length =
        (uint16_t)payload_length + FRAME_OVERHEAD;

    /* Validate destination buffer */
    if (buffer == NULL)
    {
        return 0U;
    }

    /* Validate payload pointer */
    if ((payload == NULL) && (payload_length != 0U))
    {
        return 0U;
    }

    /* Validate buffer capacity */
    if (buffer_size < frame_length)
    {
        return 0U;
    }

    /* Assign fixed frame fields */
    buffer[0] = FRAME_HEADER;
    buffer[1] = command;
    buffer[2] = payload_length;

    /* Copy payload */
    if (payload_length != 0U)
    {
        memcpy(&buffer[3], payload, payload_length);
    }

    /* Calculate and store checksum */
    buffer[frame_length - 1U] =
        CalculateChecksum(&buffer[1],
                          (uint16_t)payload_length + 2U);

    return frame_length;
}

/* Display frame in hexadecimal format */
void PrintFrame(const uint8_t *buffer, uint16_t length)
{
    if (buffer == NULL)
    {
        return;
    }

    for (uint16_t i = 0U; i < length; i++)
    {
        printf("%02X ", (unsigned int)buffer[i]);
    }

    printf("\n");
}

/* Main function */
int main(void)
{
    uint8_t command = 0x01U;

    uint8_t payload[] = {
        0x10U, 0x20U, 0x30U, 0x40U
    };

    uint8_t tx_buffer[BUFFER_SIZE];

    uint8_t payload_length = (uint8_t)sizeof(payload);

    uint16_t frame_length = BuildFrame(tx_buffer,
                                       sizeof(tx_buffer),
                                       command,
                                       payload,
                                       payload_length);

    printf("Command ID      : 0x%02X\n",
           (unsigned int)command);

    printf("Payload Length  : %u\n",
           (unsigned int)payload_length);

    printf("Buffer Capacity : %u\n",
           (unsigned int)sizeof(tx_buffer));

    printf("Frame Length    : %u\n",
           (unsigned int)frame_length);

    /* Verify frame construction */
    if (frame_length == 0U)
    {
        printf("Build Status    : FAILED\n");
        return 1;
    }

    printf("Checksum        : 0x%02X\n",
           (unsigned int)tx_buffer[frame_length - 1U]);

    printf("Build Status    : SUCCESS\n");

    printf("\nUART Frame:\n");
    PrintFrame(tx_buffer, frame_length);

    return 0;
}

