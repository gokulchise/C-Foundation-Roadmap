
#include <stdio.h>
#include <stdint.h>

/* Sort array in ascending order */
void BubbleSort(uint16_t *arr, uint16_t length)
{
    uint16_t temp;
    uint8_t swapped;

    /* Validate input parameters */
    if ((arr == NULL) || (length < 2U))
    {
        return;
    }

    for (uint16_t i = 0U; i < (length - 1U); i++)
    {
        swapped = 0U;

        for (uint16_t j = 0U; j < (length - i - 1U); j++)
        {
            /* Compare adjacent elements */
            if (arr[j] > arr[j + 1U])
            {
                /* Swap elements */
                temp = arr[j];
                arr[j] = arr[j + 1U];
                arr[j + 1U] = temp;

                swapped = 1U;
            }
        }

        /* Stop if the array is already sorted */
        if (swapped == 0U)
        {
            break;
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
    BubbleSort(sensor_data, length);

    printf("\nSorted Sensor Data:\n");
    PrintArray(sensor_data, length);

    printf("\nSorting Status: COMPLETED\n");

    return 0;
}

