
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#define BYTE_MASK     (0xFFU)
#define BYTE_COUNT    (4U)

/* Serialize 32-bit data into little-endian format */
void SerializeLittleEndian(uint32_t data,
                           uint8_t buffer[BYTE_COUNT])
{
    buffer[0] = (uint8_t)(data & BYTE_MASK);
    buffer[1] = (uint8_t)((data >> 8U)  & BYTE_MASK);
    buffer[2] = (uint8_t)((data >> 16U) & BYTE_MASK);
    buffer[3] = (uint8_t)((data >> 24U) & BYTE_MASK);
}

/* Serialize 32-bit data into big-endian format */
void SerializeBigEndian(uint32_t data,
                        uint8_t buffer[BYTE_COUNT])
{
    buffer[0] = (uint8_t)((data >> 24U) & BYTE_MASK);
    buffer[1] = (uint8_t)((data >> 16U) & BYTE_MASK);
    buffer[2] = (uint8_t)((data >> 8U)  & BYTE_MASK);
    buffer[3] = (uint8_t)(data & BYTE_MASK);
}

/* Deserialize little-endian data */
uint32_t DeserializeLittleEndian(
                    const uint8_t buffer[BYTE_COUNT])
{
    return (((uint32_t)buffer[0])        |
            ((uint32_t)buffer[1] << 8U)  |
            ((uint32_t)buffer[2] << 16U) |
            ((uint32_t)buffer[3] << 24U));
}

/* Deserialize big-endian data */
uint32_t DeserializeBigEndian(
                    const uint8_t buffer[BYTE_COUNT])
{
    return (((uint32_t)buffer[0] << 24U) |
            ((uint32_t)buffer[1] << 16U) |
            ((uint32_t)buffer[2] << 8U)  |
            ((uint32_t)buffer[3]));
}

/* Reverse the order of four bytes */
uint32_t SwapBytes32(uint32_t data)
{
    return (((data & UINT32_C(0x000000FF)) << 24U) |
            ((data & UINT32_C(0x0000FF00)) << 8U)  |
            ((data & UINT32_C(0x00FF0000)) >> 8U)  |
            ((data & UINT32_C(0xFF000000)) >> 24U));
}

/* Detect native system endianness */
uint8_t IsLittleEndian(void)
{
    uint16_t value = 0x0001U;

    const unsigned char *ptr =
        (const unsigned char *)&value;

    return (ptr[0] == 0x01U) ? 1U : 0U;
}

/* Display a byte array */
void PrintBuffer(const uint8_t buffer[BYTE_COUNT])
{
    uint8_t index;

    for (index = 0U; index < BYTE_COUNT; index++)
    {
        printf("%02X ", (unsigned int)buffer[index]);
    }

    printf("\n");
}

/* Main function */
int main(void)
{
    uint32_t data = UINT32_C(0x12345678);

    uint8_t little_endian_buffer[BYTE_COUNT];
    uint8_t big_endian_buffer[BYTE_COUNT];

    uint32_t deserialized_le;
    uint32_t deserialized_be;
    uint32_t swapped_data;

    printf("Original Data        : 0x%08" PRIX32 "\n",
           data);

    /* Serialization */
    SerializeLittleEndian(data, little_endian_buffer);
    SerializeBigEndian(data, big_endian_buffer);

    printf("\nLittle Endian Buffer : ");
    PrintBuffer(little_endian_buffer);

    printf("Big Endian Buffer    : ");
    PrintBuffer(big_endian_buffer);

    /* Deserialization */
    deserialized_le =
        DeserializeLittleEndian(little_endian_buffer);

    deserialized_be =
        DeserializeBigEndian(big_endian_buffer);

    printf("\nDeserialized LE Data : 0x%08" PRIX32 "\n",
           deserialized_le);

    printf("Deserialized BE Data : 0x%08" PRIX32 "\n",
           deserialized_be);

    /* Byte swapping */
    swapped_data = SwapBytes32(data);

    printf("\nByte Swapped Data    : 0x%08" PRIX32 "\n",
           swapped_data);

    /* Detect system endianness */
    printf("\nSystem Endianness    : %s\n",
           IsLittleEndian() ? "LITTLE ENDIAN" :
                              "BIG ENDIAN");

    /* Verify reconstructed data */
    printf("\nLE Verification      : %s\n",
           (deserialized_le == data) ? "PASS" : "FAIL");

    printf("BE Verification      : %s\n",
           (deserialized_be == data) ? "PASS" : "FAIL");

    return 0;
}

