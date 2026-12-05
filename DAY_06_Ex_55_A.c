
#include <stdio.h>
#include <stdint.h>
#include <string.h>

/* Display an 8-bit array in hexadecimal */
void PrintByteArray(const uint8_t *arr, uint16_t size)
{
    for (uint16_t i = 0U; i < size; i++)
    {
        printf("%02X ", (unsigned int)arr[i]);
    }

    printf("\n");
}

/* Main function */
int main(void)
{
    uint8_t buffer[8] = {
        0x10, 0x20, 0x30, 0x40,
        0x50, 0x60, 0x70, 0x80
    };

    uint16_t data[4];

    printf("Original Buffer:\n");
    PrintByteArray(buffer, sizeof(buffer));

    /* Clear the entire buffer */
    memset(buffer, 0x00, sizeof(buffer));

    printf("\nAfter Clearing:\n");
    PrintByteArray(buffer, sizeof(buffer));

    /* Initialize the entire buffer with 0xFF */
    memset(buffer, 0xFF, sizeof(buffer));

    printf("\nAfter Initialization:\n");
    PrintByteArray(buffer, sizeof(buffer));

    /* Initialize four bytes starting from index 2 */
    memset(buffer + 2U, 0xAA, 4U);

    printf("\nAfter Partial Initialization:\n");
    PrintByteArray(buffer, sizeof(buffer));

    /* Initialize each byte of the 16-bit array */
    memset(data, 0x01, sizeof(data));

    printf("\n16-bit Array:\n");

    for (uint16_t i = 0U;
         i < (sizeof(data) / sizeof(data[0])); i++)
    {
        printf("%04X ", (unsigned int)data[i]);
    }

    printf("\n\n16-bit Decimal Values:\n");

    for (uint16_t i = 0U;
         i < (sizeof(data) / sizeof(data[0])); i++)
    {
        printf("%u ", (unsigned int)data[i]);
    }

    printf("\n");

    return 0;
}

