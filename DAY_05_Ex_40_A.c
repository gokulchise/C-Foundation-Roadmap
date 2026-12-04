#include <stdio.h>
#include <stdint.h>

#define TOTAL_BITS    (8U)

/* Count the number of set bits */
uint8_t CountSetBits(uint8_t data)
{
    uint8_t count = 0U;

    while (data != 0U)
    {
        if ((data & 0x01U) != 0U)
        {
            count++;
        }

        data >>= 1U;
    }

    return count;
}

/* Count the number of cleared bits */
uint8_t CountClearBits(uint8_t data)
{
    return (uint8_t)(TOTAL_BITS - CountSetBits(data));
}

/* Calculate the even parity bit */
uint8_t CalculateEvenParity(uint8_t data)
{
    return (uint8_t)(CountSetBits(data) & 0x01U);
}

/* Calculate the odd parity bit */
uint8_t CalculateOddParity(uint8_t data)
{
    return (uint8_t)(CalculateEvenParity(data) ^ 0x01U);
}

/* Main function */
int main(void)
{
    uint8_t status_reg = 0xB5U;

    uint8_t set_bits = CountSetBits(status_reg);
    uint8_t clear_bits = CountClearBits(status_reg);
    uint8_t even_parity = CalculateEvenParity(status_reg);
    uint8_t odd_parity = CalculateOddParity(status_reg);

    printf("Status Register  : 0x%02X\n",
           (unsigned int)status_reg);

    printf("Set Bits         : %u\n",
           (unsigned int)set_bits);

    printf("Clear Bits       : %u\n",
           (unsigned int)clear_bits);

    printf("Current Parity   : %s\n",
           (even_parity != 0U) ? "ODD" : "EVEN");

    printf("Even Parity Bit  : %u\n",
           (unsigned int)even_parity);

    printf("Odd Parity Bit   : %u\n",
           (unsigned int)odd_parity);

    return 0;
}
