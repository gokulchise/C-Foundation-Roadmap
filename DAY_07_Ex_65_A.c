
#include <stdio.h>
#include <stdint.h>

/* Display sensor data without modifying it */
void PrintSensorData(const uint16_t *data,
                     uint16_t length)
{
    if (data == NULL)
    {
        return;
    }

    for (uint16_t i = 0U; i < length; i++)
    {
        printf("%u ", (unsigned int)data[i]);
    }

    printf("\n");
}

/* Update a particular sensor value */
uint8_t UpdateSensorValue(uint16_t *data,
                          uint16_t length,
                          uint16_t index,
                          uint16_t value)
{
    if ((data == NULL) || (index >= length))
    {
        return 0U;
    }

    data[index] = value;

    return 1U;
}

/* Safely copy sensor data */
uint8_t CopySensorData(uint16_t *dest,
                       uint16_t dest_size,
                       const uint16_t *src,
                       uint16_t src_size)
{
    if ((dest == NULL) ||
        (src == NULL) ||
        (dest_size < src_size))
    {
        return 0U;
    }

    for (uint16_t i = 0U; i < src_size; i++)
    {
        dest[i] = src[i];
    }

    return 1U;
}

/* Main function */
int main(void)
{
    uint16_t sensor_data[] = {100U, 200U, 300U, 400U};
    uint16_t backup_data[4] = {0U};

    uint16_t length = sizeof(sensor_data) /
                      sizeof(sensor_data[0]);

    /* Three types of const pointers */
    const uint16_t *ptr1 = sensor_data;

    uint16_t *const ptr2 = sensor_data;

    const uint16_t *const ptr3 = sensor_data;

    printf("Original Sensor Data:\n");
    PrintSensorData(sensor_data, length);

    /* Pointer to const data */
    printf("\nPointer 1 Value : %u\n",
           (unsigned int)*ptr1);

    ptr1 = &sensor_data[1];

    printf("Pointer 1 After Reassignment : %u\n",
           (unsigned int)*ptr1);

    /* Constant pointer to mutable data */
    *ptr2 = 150U;

    printf("\nPointer 2 Modified Value : %u\n",
           (unsigned int)*ptr2);

    /* Constant pointer to const data */
    printf("Pointer 3 Value          : %u\n",
           (unsigned int)*ptr3);

    /* Update sensor value */
    printf("\nSensor Update Status : %s\n",
           UpdateSensorValue(sensor_data,
                             length,
                             1U,
                             250U)
           ? "SUCCESS" : "FAILED");

    printf("\nUpdated Sensor Data:\n");
    PrintSensorData(sensor_data, length);

    /* Copy sensor data into backup buffer */
    printf("\nCopy Status : %s\n",
           CopySensorData(backup_data,
                          4U,
                          sensor_data,
                          length)
           ? "SUCCESS" : "FAILED");

    printf("\nBackup Sensor Data:\n");
    PrintSensorData(backup_data, 4U);

    /* Test invalid array index */
    printf("\nInvalid Index Update : %s\n",
           UpdateSensorValue(sensor_data,
                             length,
                             4U,
                             500U)
           ? "SUCCESS" : "FAILED");

    /* Test insufficient destination capacity */
    printf("Insufficient Buffer  : %s\n",
           CopySensorData(backup_data,
                          3U,
                          sensor_data,
                          length)
           ? "SUCCESS" : "FAILED");

    return 0;
}

