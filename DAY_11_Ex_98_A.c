#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <limits.h>

/* Verify target architecture assumptions */
_Static_assert(CHAR_BIT == 8 && sizeof(int) == 4 &&
               INT_MAX == INT32_MAX &&
               INT_MIN == INT32_MIN,
               "Requires 32-bit two's complement int");

/* Demonstrate integer promotion during addition */
void DemonstrateAddition(void)
{
    uint8_t a = 250U, b = 10U;
    uint16_t x = 40000U, y = 30000U;

    int sum8 = a + b;
    int sum16 = x + y;

    uint8_t result8 = (uint8_t)sum8;
    uint16_t result16 = (uint16_t)sum16;

    printf("--- Integer Promotion ---\n\n");

    printf("uint8_t Addition:\n");
    printf("a + b             : %d\n", sum8);
    printf("Operand Size      : %zu byte\n", sizeof(a));
    printf("Expression Size   : %zu bytes\n", sizeof(a + b));
    printf("uint8_t Result    : %u\n", (unsigned int)result8);

    printf("\nuint16_t Addition:\n");
    printf("x + y             : %d\n", sum16);
    printf("Operand Size      : %zu bytes\n", sizeof(x));
    printf("Expression Size   : %zu bytes\n", sizeof(x + y));
    printf("uint16_t Result   : %u\n", (unsigned int)result16);
}

/* Demonstrate bitwise integer promotion */
void DemonstrateBitwisePromotion(void)
{
    uint8_t reg = 0x0FU;

    int promoted_not = ~reg;

    uint8_t result = (uint8_t)promoted_not;

    printf("\n--- Bitwise Promotion ---\n\n");

    printf("Original Register : 0x%02X\n",
           (unsigned int)reg);

    printf("Promoted NOT      : 0x%08" PRIX32 "\n",
           (uint32_t)promoted_not);

    printf("8-bit NOT Result  : 0x%02X\n",
           (unsigned int)result);
}

/* Demonstrate safe multiplication */
void DemonstrateSafeMultiplication(void)
{
    uint16_t p = 50000U, q = 50000U;

    /* Cast before multiplication */
    uint32_t result = (uint32_t)p * q;

    printf("\n--- Safe Multiplication ---\n\n");

    printf("Operand 1        : %u\n", (unsigned int)p);
    printf("Operand 2        : %u\n", (unsigned int)q);
    printf("Safe Result      : %" PRIu32 "\n", result);
}

/* Main function */
int main(void)
{
    DemonstrateAddition();

    DemonstrateBitwisePromotion();

    DemonstrateSafeMultiplication();

    printf("\nInteger Promotion Status: COMPLETED\n");

    return 0;
}

