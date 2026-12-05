
#include <stdio.h>
#include <stdint.h>

/* Safely copy a string into the destination buffer */
uint16_t SafeStringCopy(char *dest,
                        const char *src,
                        uint16_t dest_size)
{
    uint16_t count = 0U;

    /* Validate input parameters */
    if ((dest == NULL) ||
        (src == NULL) ||
        (dest_size == 0U))
    {
        return 0U;
    }

    /* Copy characters within the destination limit */
    while ((count < (dest_size - 1U)) &&
           (*src != '\0'))
    {
        *dest = *src;

        dest++;
        src++;
        count++;
    }

    /* Null-terminate the destination string */
    *dest = '\0';

    return count;
}

/* Main function */
int main(void)
{
    char source[] = "MOTOR_START";
    char destination[8];

    uint16_t dest_size = (uint16_t)sizeof(destination);

    uint16_t copied_count = SafeStringCopy(destination,
                                          source,
                                          dest_size);

    printf("Source String      : %s\n", source);

    printf("Destination Size   : %u\n",
           (unsigned int)dest_size);

    printf("Destination String : %s\n", destination);

    printf("Copied Characters  : %u\n",
           (unsigned int)copied_count);

    /* Check whether the source was truncated */
    if (source[copied_count] != '\0')
    {
        printf("Copy Status        : TRUNCATED\n");
    }
    else
    {
        printf("Copy Status        : SUCCESS\n");
    }

    return 0;
}


