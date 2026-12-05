
#include <stdio.h>
#include <string.h>

int main(void)
{
    char source[] = "ABCDEFGH";
    char destination[9];

    char right_buffer[] = "ABCDEFGH";
    char left_buffer[]  = "ABCDEFGH";

    printf("Original Buffer  : %s\n", source);

    /* Copy data between non-overlapping buffers */
    memcpy(destination, source, sizeof(source));

    printf("\nAfter memcpy     : %s\n", destination);

    /* Move four bytes two positions towards the right */
    memmove(right_buffer + 2U, right_buffer, 4U);

    printf("After Move Right : %s\n", right_buffer);

    /* Move four bytes two positions towards the left */
    memmove(left_buffer, left_buffer + 2U, 4U);

    printf("After Move Left  : %s\n", left_buffer);

    return 0;
}

/*
- Practical embedded example — UART buffer

uint8_t rx_buffer[8] = {10, 20, 30, 40, 50, 60, 70, 80};

uint16_t received_length = 8U;
uint16_t processed_length = 3U;

memmove(rx_buffer,
        rx_buffer + processed_length,
        received_length - processed_length);

received_length -= processed_length;



- Expected Output:

Original data  : 10 20 30 40 50 60 70 80
Processed data : 10 20 30
Remaining data : 40 50 60 70 80
Valid length   : 5

This technique removes processed data from a UART receive buffer logically, without requiring an additional buffer. Bytes beyond the new valid length are not automatically cleared.

Remember: 
    Use memcpy() when memory regions do not overlap and memmove() when they may overlap.

The expected results are logically verified, not compiler-tested.

*/
