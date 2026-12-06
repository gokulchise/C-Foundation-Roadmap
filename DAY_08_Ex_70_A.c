
#include <stdio.h>
#include <stdint.h>

/* Sort array in ascending order */
void SelectionSort(uint16_t *arr, uint16_t length)
{
    uint16_t min_index;
    uint16_t temp;

    /* Validate input parameters */
    if ((arr == NULL) || (length < 2U))
    {
        return;
    }

    for (uint16_t i = 0U; i < (length - 1U); i++)
    {
        min_index = i;

        /* Find minimum element in unsorted region */
        for (uint16_t j = i + 1U; j < length; j++)
        {
            if (arr[j] < arr[min_index])
            {
                min_index = j;
            }
        }

        /* Swap minimum element into correct position */
        if (min_index != i)
        {
            temp = arr[i];
            arr[i] = arr[min_index];
            arr[min_index] = temp;
        }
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
    SelectionSort(sensor_data, length);

    printf("\nSorted Sensor Data:\n");
    PrintArray(sensor_data, length);

    printf("\nSorting Status: COMPLETED\n");

    return 0;
}