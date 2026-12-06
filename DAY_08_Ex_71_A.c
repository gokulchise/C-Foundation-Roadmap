
#include <stdio.h>
#include <stdint.h>

/* Sort array in ascending order */
void InsertionSort(uint16_t *arr, uint16_t length)
{
    uint16_t key;
    uint16_t j;

    /* Validate input parameters */
    if ((arr == NULL) || (length < 2U))
    {
        return;
    }

    /* Start sorting from index 1 */
    for (uint16_t i = 1U; i < length; i++)
    {
        key = arr[i];
        j = i;

        /* Shift larger elements towards the right */
        while ((j > 0U) && (arr[j - 1U] > key))
        {
            arr[j] = arr[j - 1U];
            j--;
        }

        /* Insert key into its correct position */
        arr[j] = key;
    }
}

/* Display array elements */
void PrintArray(const uint16_t *arr, uint16_t length)
{
    if (arr == NULL)
    {
        return;
    }

    for (uint16_t i = 0U; i < length; i++)
    {
        printf("%u ", (unsigned int)arr[i]);
    }

    printf("\n");
}

/* Main function */
int main(void)
{
    uint16_t sensor_data[] = {
        320U, 120U, 450U, 180U, 280U, 250U
    };

    uint16_t length = sizeof(sensor_data) /
                      sizeof(sensor_data[0]);

    printf("Original Sensor Data:\n");
    PrintArray(sensor_data, length);

    /* Sort sensor readings */
    InsertionSort(sensor_data, length);

    printf("\nSorted Sensor Data:\n");
    PrintArray(sensor_data, length);

    printf("\nSorting Status: COMPLETED\n");

    return 0;
}



