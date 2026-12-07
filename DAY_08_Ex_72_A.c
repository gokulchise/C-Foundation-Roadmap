
#include <stdio.h>
#include <stdint.h>

/* Find the median of three samples */
uint16_t MedianOfThree(uint16_t a,
                       uint16_t b,
                       uint16_t c)
{
    /* Check whether a is the median */
    if (((a >= b) && (a <= c)) ||
        ((a >= c) && (a <= b)))
    {
        return a;
    }
    /* Check whether b is the median */
    else if (((b >= a) && (b <= c)) ||
             ((b >= c) && (b <= a)))
    {
        return b;
    }
    /* Otherwise, c is the median */
    else
    {
        return c;
    }
}

/* Main function */
int main(void)
{
    uint16_t sample1 = 250U;
    uint16_t sample2 = 950U;
    uint16_t sample3 = 260U;

    uint16_t median = MedianOfThree(sample1,
                                    sample2,
                                    sample3);

    printf("Sample 1     : %u\n",
           (unsigned int)sample1);

    printf("Sample 2     : %u\n",
           (unsigned int)sample2);

    printf("Sample 3     : %u\n",
           (unsigned int)sample3);

    printf("\nMedian Value : %u\n",
           (unsigned int)median);

    return 0;
}
