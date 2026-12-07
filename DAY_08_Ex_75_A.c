
#include <stdio.h>
#include <stdint.h>

/* Saturating addition */
uint8_t SaturatingAdd(uint8_t a, uint8_t b)
{
    uint16_t result = (uint16_t)a + (uint16_t)b;

    /* Clamp to maximum value */
    if (result > UINT8_MAX)
    {
        return UINT8_MAX;
    }

    return (uint8_t)result;
}

/* Saturating subtraction */
uint8_t SaturatingSub(uint8_t a, uint8_t b)
{
    /* Clamp to minimum value */
    if (a < b)
    {
        return 0U;
    }

    return (uint8_t)(a - b);
}

/* Main function */
int main(void)
{
    uint8_t a = 200U;
    uint8_t b = 100U;

    uint8_t c = 50U;
    uint8_t d = 80U;

    uint8_t add_result = SaturatingAdd(a, b);
    uint8_t sub_result = SaturatingSub(c, d);

    printf("Saturating Addition:\n");

    printf("%u + %u = %u\n",
           (unsigned int)a,
           (unsigned int)b,
           (unsigned int)add_result);

    printf("\nSaturating Subtraction:\n");

    printf("%u - %u = %u\n",
           (unsigned int)c,
           (unsigned int)d,
           (unsigned int)sub_result);

    printf("\nNormal Range Operations:\n");

    printf("100 + 50 = %u\n",
           (unsigned int)SaturatingAdd(100U, 50U));

    printf("100 - 50 = %u\n",
           (unsigned int)SaturatingSub(100U, 50U));

    return 0;
}
