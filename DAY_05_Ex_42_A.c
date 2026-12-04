
#include <stdio.h>
#include <stdint.h>

#define NIBBLE_MASK         (0x0FU)
#define UPPER_NIBBLE_MASK   (0xF0U)
#define NIBBLE_SHIFT        (4U)

/* Pack two nibbles into a single byte */
uint8_t PackNibbles(uint8_t high, uint8_t low)
{
    return (uint8_t)(((high & NIBBLE_MASK) << NIBBLE_SHIFT) |
                     (low & NIBBLE_MASK));
}

/* Extract the upper nibble */
uint8_t ExtractHighNibble(uint8_t data)
{
    return (uint8_t)((data >> NIBBLE_SHIFT) & NIBBLE_MASK);
}

/* Extract the lower nibble */
uint8_t ExtractLowNibble(uint8_t data)
{
    return (uint8_t)(data & NIBBLE_MASK);
}

/* Swap the upper and lower nibbles */
uint8_t SwapNibbles(uint8_t data)
{
    return (uint8_t)(((data & NIBBLE_MASK) << NIBBLE_SHIFT) |
                    ((data & UPPER_NIBBLE_MASK) >> NIBBLE_SHIFT));
}

/* Check whether the input is a valid nibble */
uint8_t IsValidNibble(uint8_t data)
{
    return ((data & UPPER_NIBBLE_MASK) == 0U) ? 1U : 0U;
}

/* Main function */
int main(void)
{
    uint8_t high_nibble = 0x0AU;
    uint8_t low_nibble  = 0x05U;

    uint8_t packed_data;
    uint8_t extracted_high;
    uint8_t extracted_low;
    uint8_t swapped_data;

    printf("High Nibble       : 0x%02X\n",
           (unsigned int)high_nibble);

    printf("Low Nibble        : 0x%02X\n",
           (unsigned int)low_nibble);

    /* Validate the input nibbles */
    printf("\nHigh Nibble Valid : %s\n",
           IsValidNibble(high_nibble) ? "YES" : "NO");

    printf("Low Nibble Valid  : %s\n",
           IsValidNibble(low_nibble) ? "YES" : "NO");

    /* Pack both nibbles */
    packed_data = PackNibbles(high_nibble, low_nibble);

    printf("\nPacked Data       : 0x%02X\n",
           (unsigned int)packed_data);

    /* Extract both nibbles */
    extracted_high = ExtractHighNibble(packed_data);
    extracted_low  = ExtractLowNibble(packed_data);

    printf("\nExtracted High    : 0x%02X\n",
           (unsigned int)extracted_high);

    printf("Extracted Low     : 0x%02X\n",
           (unsigned int)extracted_low);

    /* Swap both nibbles */
    swapped_data = SwapNibbles(packed_data);

    printf("\nSwapped Nibbles   : 0x%02X\n",
           (unsigned int)swapped_data);

    return 0;
}

