
#include <stdio.h>
#include <stdint.h>

/* Search for a target value using binary search */
int32_t BinarySearch(const uint16_t *arr,
                     uint16_t length,
                     uint16_t target)
{
    /* Validate input parameters */
    if ((arr == NULL) || (length == 0U))
    {
        return -1;
    }

    int32_t low = 0;
    int32_t high = (int32_t)length - 1;
    int32_t mid;

    /* Search within the valid range */
    while (low <= high)
    {
        /* Calculate midpoint safely */
        mid = low + (high - low) / 2;

        if (arr[mid] == target)
        {
            return mid;
        }
        else if (arr[mid] < target)
        {
            /* Search right half */
            low = mid + 1;
        }
        else
        {
            /* Search left half */
            high = mid - 1;
        }
    }

    /* Target not found */
    return -1;
}

/* Main function */
int main(void)
{
    uint16_t sensor_data[] = {
        100U, 150U, 200U, 250U, 300U,
        350U, 400U, 450U, 500U
    };

    uint16_t length = sizeof(sensor_data) /
                      sizeof(sensor_data[0]);

    uint16_t search_value = 400U;
    int32_t search_index;

    /* Display sorted sensor data */
    printf("Sorted Sensor Data:\n");

    for (uint16_t i = 0U; i < length; i++)
    {
        printf("%u ", (unsigned int)sensor_data[i]);
    }

    /* Search for an existing value */
    search_index = BinarySearch(sensor_data,
                                length,
                                search_value);

    printf("\n\nSearch Value : %u\n",
           (unsigned int)search_value);

    printf("Search Index : %ld\n",
           (long)search_index);

    printf("Search Status: %s\n",
           (search_index >= 0) ? "FOUND" : "NOT FOUND");

    /* Search for a non-existing value */
    search_value = 425U;

    search_index = BinarySearch(sensor_data,
                                length,
                                search_value);

    printf("\nSearch Value : %u\n",
           (unsigned int)search_value);

    printf("Search Index : %ld\n",
           (long)search_index);

    printf("Search Status: %s\n",
           (search_index >= 0) ? "FOUND" : "NOT FOUND");

    return 0;
}

