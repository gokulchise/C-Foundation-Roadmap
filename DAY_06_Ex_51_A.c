
#include <stdio.h>
#include <stdint.h>

/* Calculate string length within the buffer limit */
uint16_t BoundedStringLength(const char *str,
                             uint16_t max_length)
{
    uint16_t length = 0U;

    if ((str == NULL) || (max_length == 0U))
    {
        return 0U;
    }

    while ((length < max_length) && (*str != '\0'))
    {
        length++;
        str++;
    }

    return length;
}

/* Check whether the string is null-terminated */
uint8_t IsNullTerminated(const char *str,
                         uint16_t max_length)
{
    if ((str == NULL) || (max_length == 0U))
    {
        return 0U;
    }

    return (BoundedStringLength(str, max_length) <
            max_length) ? 1U : 0U;
}

/* Main function */
int main(void)
{
    char rx_buffer[] = "MOTOR_START";

    uint16_t max_length = (uint16_t)sizeof(rx_buffer);

    uint16_t length =
        BoundedStringLength(rx_buffer, max_length);

    uint8_t terminated =
        IsNullTerminated(rx_buffer, max_length);

    printf("Received String : ");

    /* Print safely within the buffer boundary */
    for (uint16_t i = 0U; i < length; i++)
    {
        printf("%c", rx_buffer[i]);
    }

    printf("\nBuffer Size     : %u\n",
           (unsigned int)max_length);

    printf("String Length   : %u\n",
           (unsigned int)length);

    printf("Null Terminated : %s\n",
           terminated ? "YES" : "NO");

    return 0;
}

