
#include <stdio.h>
#include <stdint.h>

/* Reverse the array in-place */
void ReverseArray(uint16_t *arr, uint16_t size)
{
    /* Handle empty and single-element arrays */
    if ((arr == NULL) || (size <= 1U))
    {
        return;
    }

    uint16_t left = 0U;
    uint16_t right = size - 1U;
    uint16_t temp;

    while (left < right)
    {
        /* Swap elements */
        temp = arr[left];
        arr[left] = arr[right];
        arr[right] = temp;

        /* Move towards the centre */
        left++;
        right--;
    }
}

/* Display array elements */
void PrintArray(const uint16_t *arr, uint16_t size)
{
    if (arr == NULL)
    {
        return;
    }

    for (uint16_t i = 0U; i < size; i++)
    {
        printf("%u ", (unsigned int)arr[i]);
    }

    printf("\n");
}

/* Main function */
int main(void)
{
    uint16_t data[] = {10, 20, 30, 40, 50, 60};

    uint16_t size = (uint16_t)(sizeof(data) /
                               sizeof(data[0]));

    printf("Total Elements : %u\n", (unsigned int)size);

    printf("\nOriginal Array:\n");
    PrintArray(data, size);

    /* Reverse the original array */
    ReverseArray(data, size);

    printf("\nReversed Array:\n");
    PrintArray(data, size);

    return 0;
}

