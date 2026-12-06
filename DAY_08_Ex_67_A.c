
#include <stdio.h>
#include <stdint.h>

/* Search for a target value in an array */
int32_t LinearSearch(const uint16_t *arr,
                     uint16_t length,
                     uint16_t target)
{
    /* Validate input parameters */
    if ((arr == NULL) || (length == 0U))
    {
        return -1;
    }

    /* Search each array element */
    for (uint16_t i = 0U; i < length; i++)
    {
        if (arr[i] == target)
        {
            return (int32_t)i;
        }
    }

    /* Target not found */
    return -1;
}

/* Main function */
int main(void)
{
    uint16_t sensor_data[] = {
        120U, 250U, 180U, 320U, 450U, 280U
    };

    uint16_t length = sizeof(sensor_data) /
                      sizeof(sensor_data[0]);

    uint16_t search_value = 320U;
    int32_t search_index;

    /* Display sensor data */
    printf("Sensor Data:\n");

    for (uint16_t i = 0U; i < length; i++)
    {
        printf("%u ", (unsigned int)sensor_data[i]);
    }

    /* Search for an existing value */
    search_index = LinearSearch(sensor_data,
                                length,
                                search_value);

    printf("\n\nSearch Value : %u\n",
           (unsigned int)search_value);

    printf("Search Index : %ld\n",
           (long)search_index);

    printf("Search Status: %s\n",
           (search_index >= 0) ? "FOUND" : "NOT FOUND");

    /* Search for a non-existing value */
    search_value = 500U;

    search_index = LinearSearch(sensor_data,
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


