
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

/* Display sensor readings */
void PrintSensorData(const uint16_t *data, uint16_t size)
{
    for (uint16_t i = 0U; i < size; i++)
    {
        printf("%u ", (unsigned int)data[i]);
    }

    printf("\n");
}

/* Main function */
int main(void)
{
    uint16_t initial_size = 4U;
    uint16_t new_size = 6U;

    uint16_t *sensor_data = NULL;
    uint16_t *temp = NULL;

    /* Step 1: Allocate memory using malloc() */
    sensor_data = malloc(initial_size * sizeof(*sensor_data));

    if (sensor_data == NULL)
    {
        printf("Memory Allocation : FAILED\n");
        return 1;
    }

    printf("Memory Allocation : SUCCESS\n");

    printf("Allocated Bytes   : %zu\n",
           initial_size * sizeof(*sensor_data));

    /* Initialize sensor readings */
    for (uint16_t i = 0U; i < initial_size; i++)
    {
        sensor_data[i] = (i + 1U) * 100U;
    }

    printf("\nInitial Sensor Data:\n");
    PrintSensorData(sensor_data, initial_size);

    /* Step 2: Resize memory using realloc() */
    temp = realloc(sensor_data,
                   new_size * sizeof(*sensor_data));

    if (temp == NULL)
    {
        printf("Memory Reallocation : FAILED\n");

        free(sensor_data);
        sensor_data = NULL;

        return 1;
    }

    sensor_data = temp;
    temp = NULL;

    printf("\nMemory Reallocation : SUCCESS\n");

    printf("Allocated Bytes     : %zu\n",
           new_size * sizeof(*sensor_data));

    /* Initialize newly allocated elements */
    for (uint16_t i = initial_size; i < new_size; i++)
    {
        sensor_data[i] = (i + 1U) * 100U;
    }

    printf("\nUpdated Sensor Data:\n");
    PrintSensorData(sensor_data, new_size);

    /* Step 3: Release allocated memory */
    free(sensor_data);
    sensor_data = NULL;

    printf("\nMemory Released Successfully\n");

    /* Step 4: Allocate zero-initialized memory */
    sensor_data = calloc(initial_size, sizeof(*sensor_data));

    if (sensor_data == NULL)
    {
        printf("Calloc Allocation : FAILED\n");
        return 1;
    }

    printf("\nCalloc Sensor Data:\n");
    PrintSensorData(sensor_data, initial_size);

    /* Release allocated memory */
    free(sensor_data);
    sensor_data = NULL;

    printf("\nMemory Released Successfully\n");

    return 0;
}

