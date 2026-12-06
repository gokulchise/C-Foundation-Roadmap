
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

#define PACKET_SIZE    (7U)

/* Packet structure */
typedef struct
{
    uint8_t  command;
    uint32_t timestamp;
    uint16_t sensor_value;
} Packet_t;

/* Serialize structure into a byte buffer */
uint8_t SerializePacket(const Packet_t *packet,
                        uint8_t *buffer,
                        uint16_t buffer_size)
{
    /* Validate input parameters */
    if ((packet == NULL) ||
        (buffer == NULL) ||
        (buffer_size < PACKET_SIZE))
    {
        return 0U;
    }

    /* Serialize command */
    buffer[0] = packet->command;

    /* Serialize timestamp in little-endian format */
    buffer[1] = (uint8_t)(packet->timestamp & 0xFFU);

    buffer[2] = (uint8_t)((packet->timestamp >> 8U)
                          & 0xFFU);

    buffer[3] = (uint8_t)((packet->timestamp >> 16U)
                          & 0xFFU);

    buffer[4] = (uint8_t)((packet->timestamp >> 24U)
                          & 0xFFU);

    /* Serialize sensor value in little-endian format */
    buffer[5] = (uint8_t)(packet->sensor_value & 0xFFU);

    buffer[6] = (uint8_t)((packet->sensor_value >> 8U)
                          & 0xFFU);

    return 1U;
}

/* Deserialize byte buffer into a structure */
uint8_t DeserializePacket(Packet_t *packet,
                          const uint8_t *buffer,
                          uint16_t buffer_size)
{
    /* Validate input parameters */
    if ((packet == NULL) ||
        (buffer == NULL) ||
        (buffer_size < PACKET_SIZE))
    {
        return 0U;
    }

    /* Deserialize command */
    packet->command = buffer[0];

    /* Reconstruct 32-bit timestamp */
    packet->timestamp = ((uint32_t)buffer[1]) |
                        ((uint32_t)buffer[2] << 8U) |
                        ((uint32_t)buffer[3] << 16U) |
                        ((uint32_t)buffer[4] << 24U);

    /* Reconstruct 16-bit sensor value */
    packet->sensor_value =
        (uint16_t)(((uint16_t)buffer[5]) |
                   ((uint16_t)buffer[6] << 8U));

    return 1U;
}

/* Display packet members */
void PrintPacket(const Packet_t *packet)
{
    if (packet == NULL)
    {
        return;
    }

    printf("Command      : 0x%02X\n",
           (unsigned int)packet->command);

    printf("Timestamp    : 0x%08lX\n",
           (unsigned long)packet->timestamp);

    printf("Sensor Value : 0x%04X\n",
           (unsigned int)packet->sensor_value);
}

/* Display serialized buffer */
void PrintBuffer(const uint8_t *buffer,
                 uint16_t length)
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
    Packet_t tx_packet = {
        0x01U,
        0x12345678U,
        0xABCDU
    };

    Packet_t rx_packet = {0};

    uint8_t buffer[PACKET_SIZE];

    /* Examine structure memory layout */
    printf("Structure Size    : %zu bytes\n",
           sizeof(Packet_t));

    printf("Command Offset    : %zu\n",
           offsetof(Packet_t, command));

    printf("Timestamp Offset  : %zu\n",
           offsetof(Packet_t, timestamp));

    printf("Sensor Offset     : %zu\n",
           offsetof(Packet_t, sensor_value));

    /* Display original packet */
    printf("\nOriginal Packet:\n");
    PrintPacket(&tx_packet);

    /* Serialize packet */
    if (SerializePacket(&tx_packet,
                        buffer,
                        sizeof(buffer)) == 0U)
    {
        printf("\nSerialization Status : FAILED\n");
        return 1;
    }

    printf("\nSerialization Status : SUCCESS\n");

    printf("\nSerialized Buffer:\n");
    PrintBuffer(buffer, sizeof(buffer));

    printf("\nSerialized Size : %zu bytes\n",
           sizeof(buffer));

    /* Deserialize packet */
    if (DeserializePacket(&rx_packet,
                          buffer,
                          sizeof(buffer)) == 0U)
    {
        printf("\nDeserialization Status : FAILED\n");
        return 1;
    }

    printf("\nDeserialization Status : SUCCESS\n");

    /* Display reconstructed packet */
    printf("\nReconstructed Packet:\n");
    PrintPacket(&rx_packet);

    return 0;
}
