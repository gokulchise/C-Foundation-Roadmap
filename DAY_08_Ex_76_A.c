
#include <stdio.h>
#include <stdint.h>

#define FIXED_POINT_SCALE    (256L)
#define FILTER_DIVISOR       (4L)

/* Integer fixed-point low-pass filter */
uint16_t LowPassFilter(uint16_t input,
                       int32_t *filter_state)
{
    int32_t input_scaled;
    int32_t difference;

    /* Validate pointer */
    if (filter_state == NULL)
    {
        return input;
    }

    /* Convert input to fixed-point format */
    input_scaled = (int32_t)input * FIXED_POINT_SCALE;

    /* Calculate difference */
    difference = input_scaled - *filter_state;

    /* Update filter state */
    *filter_state += difference / FILTER_DIVISOR;

    /* Convert back to integer format */
    return (uint16_t)(*filter_state / FIXED_POINT_SCALE);
}

/* Main function */
int main(void)
{
    uint16_t sensor_data[] = {
        100U, 100U, 180U, 180U, 180U, 100U
    };

    uint16_t length = sizeof(sensor_data) /
                      sizeof(sensor_data[0]);

    /* Initialize filter state */
    int32_t filter_state =
        (int32_t)sensor_data[0] * FIXED_POINT_SCALE;

    uint16_t filtered_output;

    printf("Sample    Raw Input    Filtered Output\n");
    printf("--------------------------------------\n");

    for (uint16_t i = 0U; i < length; i++)
    {
        filtered_output = LowPassFilter(
            sensor_data[i],
            &filter_state);

        printf("%-10u%-13u%u\n",
               (unsigned int)(i + 1U),
               (unsigned int)sensor_data[i],
               (unsigned int)filtered_output);
    }

    printf("\nFiltering Status: COMPLETED\n");

    return 0;
}
