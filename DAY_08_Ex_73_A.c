
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#define HISTOGRAM_SIZE    (6U)

/* Build frequency histogram */
uint16_t BuildHistogram(const uint8_t *arr,
                        uint16_t length,
                        uint16_t *histogram,
                        uint16_t histogram_size)
{
    uint16_t valid_count = 0U;

    /* Validate histogram */
    if ((histogram == NULL) || (histogram_size == 0U))
    {
        return 0U;
    }

    /* Reset histogram counters */
    for (uint16_t i = 0U; i < histogram_size; i++)
    {
        histogram[i] = 0U;
    }

    /* Validate input array */
    if (arr == NULL)
    {
        return 0U;
    }

    /* Count valid sensor readings */
    for (uint16_t i = 0U; i < length; i++)
    {
        if (arr[i] < histogram_size)
        {
            histogram[arr[i]]++;
            valid_count++;
        }
    }

    return valid_count;
}

/* Find the most frequently occurring value */
int32_t FindMode(const uint16_t *histogram,
                 uint16_t histogram_size)
{
    uint16_t max_frequency = 0U;
    int32_t mode = -1;

    if ((histogram == NULL) || (histogram_size == 0U))
    {
        return -1;
    }

    for (uint16_t i = 0U; i < histogram_size; i++)
    {
        if (histogram[i] > max_frequency)
        {
            max_frequency = histogram[i];
            mode = (int32_t)i;
        }
    }

    return mode;
}

/* Display histogram */
void PrintHistogram(const uint16_t *histogram,
                    uint16_t histogram_size)
{
    if (histogram == NULL)
    {
        return;
    }

    for (uint16_t i = 0U; i < histogram_size; i++)
    {
        printf("Value %u : %u ",
               (unsigned int)i,
               (unsigned int)histogram[i]);

        /* Print frequency bar */
        for (uint16_t j = 0U; j < histogram[i]; j++)
        {
            printf("*");
        }

        printf("\n");
    }
}

/* Main function */
int main(void)
{
    uint8_t sensor_data[] = {
        1U, 3U, 2U, 3U, 4U,
        2U, 3U, 5U, 1U, 3U
    };

    uint16_t histogram[HISTOGRAM_SIZE] = {0U};

    uint16_t length = sizeof(sensor_data) /
                      sizeof(sensor_data[0]);

    printf("Sensor Data:\n");

    for (uint16_t i = 0U; i < length; i++)
    {
        printf("%u ", (unsigned int)sensor_data[i]);
    }

    /* Build histogram */
    uint16_t valid_count = BuildHistogram(
        sensor_data,
        length,
        histogram,
        HISTOGRAM_SIZE);

    /* Find mode */
    int32_t mode = FindMode(histogram, HISTOGRAM_SIZE);

    printf("\n\nFrequency Histogram:\n");
    PrintHistogram(histogram, HISTOGRAM_SIZE);

    printf("\nTotal Samples   : %u\n",
           (unsigned int)length);

    printf("Valid Samples   : %u\n",
           (unsigned int)valid_count);

    printf("Invalid Samples : %u\n",
           (unsigned int)(length - valid_count));

    if (mode >= 0)
    {
        printf("\nMode Value      : %" PRId32 "\n", mode);

        printf("Mode Frequency  : %u\n",
               (unsigned int)histogram[mode]);
    }
    else
    {
        printf("\nNo valid samples found.\n");
    }

    return 0;
}
