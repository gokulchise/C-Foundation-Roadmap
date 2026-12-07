
#include <stdio.h>
#include <stdint.h>

#define LUT_SIZE    (5U)

/* Perform lookup table linear interpolation */
int16_t LookupInterpolate(const uint16_t *x_table,
                          const int16_t *y_table,
                          uint16_t length,
                          uint16_t input)
{
    int64_t dx;
    int64_t dy;
    int64_t range;
    int64_t result;

    /* Validate input parameters */
    if ((x_table == NULL) ||
        (y_table == NULL) ||
        (length < 2U))
    {
        return INT16_MIN;
    }

    /* Validate ADC table ordering */
    for (uint16_t i = 1U; i < length; i++)
    {
        if (x_table[i] <= x_table[i - 1U])
        {
            return INT16_MIN;
        }
    }

    /* Validate temperature entries */
    for (uint16_t i = 0U; i < length; i++)
    {
        if (y_table[i] == INT16_MIN)
        {
            return INT16_MIN;
        }
    }

    /* Clamp to lower endpoint */
    if (input <= x_table[0])
    {
        return y_table[0];
    }

    /* Clamp to upper endpoint */
    if (input >= x_table[length - 1U])
    {
        return y_table[length - 1U];
    }

    /* Find the correct interpolation interval */
    for (uint16_t i = 0U; i < (length - 1U); i++)
    {
        if ((input >= x_table[i]) &&
            (input <= x_table[i + 1U]))
        {
            dx = (int64_t)input - x_table[i];

            dy = (int64_t)y_table[i + 1U] -
                 y_table[i];

            range = (int64_t)x_table[i + 1U] -
                    x_table[i];

            /* Linear interpolation */
            result = y_table[i] + ((dx * dy) / range);

            return (int16_t)result;
        }
    }

    return INT16_MIN;
}

/* Main function */
int main(void)
{
    const uint16_t adc_table[LUT_SIZE] = {
        0U, 250U, 500U, 750U, 1000U
    };

    const int16_t temp_table[LUT_SIZE] = {
        0, 25, 50, 75, 100
    };

    uint16_t adc_value = 625U;

    int16_t temperature = LookupInterpolate(
        adc_table,
        temp_table,
        LUT_SIZE,
        adc_value);

    printf("ADC Input               : %u\n",
           (unsigned int)adc_value);

    if (temperature != INT16_MIN)
    {
        printf("Interpolated Temperature: %d C\n",
               (int)temperature);
    }
    else
    {
        printf("Interpolation Error\n");
    }

    return 0;
}
