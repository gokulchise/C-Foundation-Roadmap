
#include <stdio.h>
#include <stdint.h>

#define EN_OPTIMIZATION (0U)

#define WINDOW_SIZE     (3U)

#if(EN_OPTIMIZATION)
/* Optimized approach */
void MovingAverageFilter(const uint16_t *input,
                         uint16_t *output,
                         uint16_t size,
                         uint16_t window_size)
{
    uint32_t sum = 0U;

    if ((window_size == 0U) || (window_size > size))
    {
        return;
    }

    /* Calculate the initial window sum */
    for (uint16_t i = 0U; i < window_size; i++)
    {
        sum += input[i];
    }

    output[0] = (uint16_t)(sum / window_size);

    /* Slide the window */
    for (uint16_t i = window_size; i < size; i++)
    {
        sum -= input[i - window_size];
        sum += input[i];

        output[i - window_size + 1U] =
            (uint16_t)(sum / window_size);
    }
    
    printf("----- Optimized approach ----- \n");
}

#else

/* Moving average filter */
void MovingAverageFilter(const uint16_t *input,
                         uint16_t *output,
                         uint16_t size,
                         uint16_t window_size)
{
    uint32_t sum;
    uint16_t output_size;

    /* Validate window size */
    if ((window_size == 0U) || (window_size > size))
    {
        return;
    }

    output_size = (uint16_t)(size - window_size + 1U);

    for (uint16_t i = 0U; i < output_size; i++)
    {
        sum = 0U;

        for (uint16_t j = 0U; j < window_size; j++)
        {
            sum += input[i + j];
        }

        output[i] = (uint16_t)(sum / window_size);
    }
    
    printf("----- Normal approach ----- \n");
    
}

#endif

/* Display array elements */
void PrintArray(const uint16_t *arr, uint16_t size)
{
    for (uint16_t i = 0U; i < size; i++)
    {
        printf("%u ", (unsigned int)arr[i]);
    }

    printf("\n");
}

/* Main function */
int main(void)
{
    uint16_t adc_samples[] = {
        1000, 1200, 900, 1500, 1100, 1300, 800, 1600
    };

    uint16_t size = (uint16_t)(sizeof(adc_samples) /
                               sizeof(adc_samples[0]));

    uint16_t filtered_samples[sizeof(adc_samples) /
                              sizeof(adc_samples[0])];

    uint16_t output_size;

    /* Validate window size */
    if ((WINDOW_SIZE == 0U) || (WINDOW_SIZE > size))
    {
        printf("Invalid Window Size\n");
        return 1;
    }

    output_size = (uint16_t)(size - WINDOW_SIZE + 1U);

    /* Apply moving average filter */
    MovingAverageFilter(adc_samples,
                        filtered_samples,
                        size,
                        WINDOW_SIZE);

    printf("Original ADC Samples:\n");
    PrintArray(adc_samples, size);

    printf("\nWindow Size    : %u\n",
           (unsigned int)WINDOW_SIZE);

    printf("Input Samples  : %u\n",
           (unsigned int)size);

    printf("Output Samples : %u\n",
           (unsigned int)output_size);

    printf("\nFiltered ADC Samples:\n");
    PrintArray(filtered_samples, output_size);

    return 0;
}
