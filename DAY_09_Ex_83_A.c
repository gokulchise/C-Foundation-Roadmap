
#include <stdio.h>
#include <stdint.h>

#define PACKET_HEADER       (0xAAU)
#define PACKET_FOOTER       (0x55U)
#define MAX_PAYLOAD_SIZE    (8U)
#define PACKET_OVERHEAD     (5U)

#define PACKET_VALID        (1U)
#define PACKET_INVALID      (0U)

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

    /* Retain lower eight bits */
    return (uint8_t)(sum & 0xFFU);
}

/* Validate received packet */
uint8_t ValidatePacket(const uint8_t *packet,
                       uint16_t length)
{
    uint8_t payload_length;
    uint8_t received_checksum;
    uint8_t calculated_checksum;
    uint16_t expected_length;

    /* Validate pointer and minimum packet size */
    if ((packet == NULL) ||
        (length < PACKET_OVERHEAD))
    {
        return PACKET_INVALID;
    }

    /* Validate header and footer */
    if ((packet[0] != PACKET_HEADER) ||
        (packet[length - 1U] != PACKET_FOOTER))
    {
        return PACKET_INVALID;
    }

    /* Validate payload length */
    payload_length = packet[1];

    if (payload_length > MAX_PAYLOAD_SIZE)
    {
        return PACKET_INVALID;
    }

    /* Validate total packet size */
    expected_length = payload_length + PACKET_OVERHEAD;

    if (length != expected_length)
    {
        return PACKET_INVALID;
    }

    /* Extract received checksum */
    received_checksum = packet[length - 2U];

    /* Calculate checksum of Length, Command and Payload */
    calculated_checksum = CalculateChecksum(
        &packet[1],
        payload_length + 2U);

    printf("Received Checksum   : 0x%02X\n",
           (unsigned int)received_checksum);

    printf("Calculated Checksum : 0x%02X\n",
           (unsigned int)calculated_checksum);

    /* Compare checksums */
    if (received_checksum == calculated_checksum)
    {
        return PACKET_VALID;
    }

    return PACKET_INVALID;
}

/* Main function */
int main(void)
{
    /* Valid packet */
    uint8_t packet1[] = {
        0xAAU, 0x03U, 0x01U,
        0x10U, 0x20U, 0x30U,
        0x64U, 0x55U
    };

    /* Corrupted packet */
    uint8_t packet2[] = {
        0xAAU, 0x03U, 0x01U,
        0x10U, 0x25U, 0x30U,
        0x64U, 0x55U
    };

    uint16_t valid_count = 0U;
    uint16_t invalid_count = 0U;

    uint8_t status;

    /* Validate packet 1 */
    printf("Packet 1:\n");

    status = ValidatePacket(packet1, sizeof(packet1));

    if (status == PACKET_VALID)
    {
        valid_count++;
        printf("Packet Status       : VALID\n");
    }
    else
    {
        invalid_count++;
        printf("Packet Status       : INVALID\n");
    }

    /* Validate packet 2 */
    printf("\nPacket 2:\n");

    status = ValidatePacket(packet2, sizeof(packet2));

    if (status == PACKET_VALID)
    {
        valid_count++;
        printf("Packet Status       : VALID\n");
    }
    else
    {
        invalid_count++;
        printf("Packet Status       : INVALID\n");
    }

    printf("\nTotal Valid Packets   : %u\n",
           (unsigned int)valid_count);

    printf("Total Invalid Packets : %u\n",
           (unsigned int)invalid_count);

    printf("\nChecksum Validation Status: COMPLETED\n");

    return 0;
}
