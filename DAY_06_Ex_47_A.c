
#include <stdio.h>
#include <stdint.h>

#define EN_7_ITERATION_DIS_28()     0U

/* Find minimum value */
uint16_t FindMinimum(const uint16_t *arr, uint16_t size)
{
    uint16_t min = arr[0];

    for (uint16_t i = 1U; i < size; i++)
    {
        if (arr[i] < min)
        {
            min = arr[i];
        }
    }

    return min;
}

/* Find maximum value */
uint16_t FindMaximum(const uint16_t *arr, uint16_t size)
{
    uint16_t max = arr[0];

    for (uint16_t i = 1U; i < size; i++)
    {
        if (arr[i] > max)
        {
            max = arr[i];
        }
    }

    return max;
}

/* Find minimum value index */
uint16_t FindMinimumIndex(const uint16_t *arr, uint16_t size)
{
    uint16_t min_index = 0U;

    for (uint16_t i = 1U; i < size; i++)
    {
        if (arr[i] < arr[min_index])
        {
            min_index = i;
        }
    }

    return min_index;
}

/* Find maximum value index */
uint16_t FindMaximumIndex(const uint16_t *arr, uint16_t size)
{
    uint16_t max_index = 0U;

    for (uint16_t i = 1U; i < size; i++)
    {
        if (arr[i] > arr[max_index])
        {
            max_index = i;
        }
    }

    return max_index;
}

/* Optimized approach — Single loop */
void FindMinMax(const uint16_t *arr,
                uint16_t size,
                uint16_t *min,
                uint16_t *max,
                uint16_t *min_index,
                uint16_t *max_index)
{
    *min = arr[0];
    *max = arr[0];

    *min_index = 0U;
    *max_index = 0U;

    for (uint16_t i = 1U; i < size; i++)
    {
        if (arr[i] < *min)
        {
            *min = arr[i];
            *min_index = i;
        }

        if (arr[i] > *max)
        {
            *max = arr[i];
            *max_index = i;
        }
    }
}




/* Main function */
int main(void)
{
    uint16_t adc_samples[] = {
        1200, 850, 2300, 4095, 1500, 300, 2048, 1800
    };

    uint16_t size = (uint16_t)(sizeof(adc_samples) /
                               sizeof(adc_samples[0]));
                               
    uint16_t min, max, min_index, max_index;

#if(EN_7_ITERATION_DIS_28()) 

    FindMinMax(adc_samples, size,
           &min, &max, &min_index, &max_index);
          
    printf("Optimized approach: 7 iterations \n");

#else   

    min = FindMinimum(adc_samples, size);
    max = FindMaximum(adc_samples, size);

    min_index = FindMinimumIndex(adc_samples, size);
    max_index = FindMaximumIndex(adc_samples, size);
    
    printf("Normal approach: 28 iterations \n");
      
#endif

    printf("Total Samples : %u\n", (unsigned int)size);

    printf("\nMinimum Value : %u\n", (unsigned int)min);
    printf("Minimum Index : %u\n", (unsigned int)min_index);

    printf("\nMaximum Value : %u\n", (unsigned int)max);
    printf("Maximum Index : %u\n", (unsigned int)max_index);

    return 0;
}

