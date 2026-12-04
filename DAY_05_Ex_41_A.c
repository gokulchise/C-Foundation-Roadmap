
#include <stdio.h>
#include <stdint.h>

#define TOTAL_BITS    (8U)

/* Rotate left by one bit */
uint8_t RotateLeftOneBit(uint8_t data)
{
    return (uint8_t)(((unsigned int)data << 1U) |
                    ((unsigned int)data >> 7U));
}

/* Rotate right by one bit */
uint8_t RotateRightOneBit(uint8_t data)
{
    return (uint8_t)(((unsigned int)data >> 1U) |
                    ((unsigned int)data << 7U));
}

/* Rotate left by multiple bits */
uint8_t RotateLeft(uint8_t data, uint8_t positions)
{
    /* Normalize rotation positions */
    positions %= TOTAL_BITS;

    /* Handle zero rotation */
    if (positions == 0U)
    {
        return data;
    }

    return (uint8_t)(((unsigned int)data << positions) |
                    ((unsigned int)data >> (TOTAL_BITS - positions)));
}

/* Rotate right by multiple bits */
uint8_t RotateRight(uint8_t data, uint8_t positions)
{
    /* Normalize rotation positions */
    positions %= TOTAL_BITS;

    /* Handle zero rotation */
    if (positions == 0U)
    {
        return data;
    }

    return (uint8_t)(((unsigned int)data >> positions) |
                    ((unsigned int)data << (TOTAL_BITS - positions)));
}

/* Main function */
int main(void)
{
    uint8_t data = 0xB5U;
    uint8_t positions = 3U;

    uint8_t rol_one = RotateLeftOneBit(data);
    uint8_t ror_one = RotateRightOneBit(data);

    uint8_t rol_multiple = RotateLeft(data, positions);
    uint8_t ror_multiple = RotateRight(data, positions);

    printf("Original Data        : 0x%02X\n",
           (unsigned int)data);

    printf("Rotation Positions   : %u\n",
           (unsigned int)positions);

    printf("\n");

    printf("Rotate Left  (1 Bit) : 0x%02X\n",
           (unsigned int)rol_one);

    printf("Rotate Right (1 Bit) : 0x%02X\n",
           (unsigned int)ror_one);

    printf("\n");

    printf("Rotate Left  (%u Bit) : 0x%02X\n",
           (unsigned int)positions,
           (unsigned int)rol_multiple);

    printf("Rotate Right (%u Bit) : 0x%02X\n",
           (unsigned int)positions,
           (unsigned int)ror_multiple);

    return 0;
}
