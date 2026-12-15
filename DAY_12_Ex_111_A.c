#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <assert.h>

/* Pointer operation status codes */
typedef enum
{
    PTR_SUCCESS,
    PTR_NULL_POINTER,
    PTR_INVALID_LENGTH,
    PTR_OVERFLOW

} PointerStatus_t;

/* Read-only sensor interface */
PointerStatus_t Sensor_Read(const int32_t *sensor,
                            int32_t *output)
{
    if (sensor == NULL || output == NULL)
        return PTR_NULL_POINTER;

    *output = *sensor;

    return PTR_SUCCESS;
}

/* Writable data with a fixed pointer */
PointerStatus_t Sensor_Update(int32_t *const sensor,
                              int32_t value)
{
    if (sensor == NULL)
        return PTR_NULL_POINTER;

    *sensor = value;

    return PTR_SUCCESS;
}

/* Read-only data with a fixed pointer */
PointerStatus_t Calibration_Read(
    const int32_t *const calibration,
    int32_t *output)
{
    return Sensor_Read(calibration, output);
}

/* Safely calculate the sum of a read-only buffer */
PointerStatus_t Buffer_Sum(const int32_t *buffer,
                           size_t length,
                           int32_t *sum)
{
    if (buffer == NULL || sum == NULL)
        return PTR_NULL_POINTER;

    if (length == 0U)
        return PTR_INVALID_LENGTH;

    int32_t total = 0;

    for (size_t i = 0U; i < length; ++i)
    {
        int32_t value = *(buffer + i);

        /* Detect overflow and underflow */
        if ((value > 0 && total > INT32_MAX - value) ||
            (value < 0 && total < INT32_MIN - value))
        {
            return PTR_OVERFLOW;
        }

        total += value;
    }

    *sum = total;

    return PTR_SUCCESS;
}

/* Main function */
int main(void)
{
    int32_t sensor1 = 100;
    int32_t sensor2 = 200;

    const int32_t calibration_value = 1000;

    int32_t samples[] = {10, 20, 30, 40, 50};

    size_t length = sizeof(samples) / sizeof(samples[0]);

    int32_t output = 0;
    int32_t sum = 0;

    puts("--- Const-Correct Pointer Interfaces ---\n");

    /* 1. Read sensor */
    assert(Sensor_Read(&sensor1, &output)
           == PTR_SUCCESS);

    assert(output == 100);

    printf("Sensor Read        : %" PRId32 "\n", output);

    /* 2. Update sensor */
    assert(Sensor_Update(&sensor1, 500)
           == PTR_SUCCESS);

    assert(sensor1 == 500);

    printf("Sensor Updated     : %" PRId32 "\n", sensor1);

    /* 3. Read calibration */
    assert(Calibration_Read(&calibration_value, &output)
           == PTR_SUCCESS);

    assert(output == 1000);

    printf("Calibration Value  : %" PRId32 "\n", output);

    /* 4. Calculate buffer sum */
    assert(Buffer_Sum(samples, length, &sum)
           == PTR_SUCCESS);

    assert(sum == 150);

    printf("Buffer Sum         : %" PRId32 "\n", sum);

    puts("\n--- Pointer Demonstration ---\n");

    /* 5. Pointer to constant */
    const int32_t *read_ptr = &sensor1;

    puts("Pointer to Constant:");

    printf("Initial Value      : %" PRId32 "\n",
           *read_ptr);

    read_ptr = &sensor2;

    printf("Reassigned Value   : %" PRId32 "\n",
           *read_ptr);

    /* *read_ptr = 300; */ /* Invalid */

    /* 6. Constant pointer */
    int32_t *const fixed_ptr = &sensor1;

    *fixed_ptr = 750;

    puts("\nConstant Pointer:");

    printf("Updated Value      : %" PRId32 "\n",
           *fixed_ptr);

    /* fixed_ptr = &sensor2; */ /* Invalid */

    /* 7. Constant pointer to constant */
    const int32_t *const fixed_read_ptr =
        &calibration_value;

    puts("\nConstant Pointer to Constant:");

    printf("Read-only Value    : %" PRId32 "\n",
           *fixed_read_ptr);

    /* *fixed_read_ptr = 500; */    /* Invalid */
    /* fixed_read_ptr = &sensor1; */ /* Invalid */

    /* 8. Boundary tests */
    puts("\n--- Boundary Tests ---\n");

    /* NULL pointer validation */
    assert(Sensor_Read(NULL, &output)
           == PTR_NULL_POINTER);

    assert(Sensor_Read(&sensor1, NULL)
           == PTR_NULL_POINTER);

    assert(Sensor_Update(NULL, 500)
           == PTR_NULL_POINTER);

    assert(Calibration_Read(NULL, &output)
           == PTR_NULL_POINTER);

    assert(Calibration_Read(&calibration_value, NULL)
           == PTR_NULL_POINTER);

    assert(Buffer_Sum(NULL, length, &sum)
           == PTR_NULL_POINTER);

    assert(Buffer_Sum(samples, length, NULL)
           == PTR_NULL_POINTER);

    puts("NULL Pointer Test        : PASSED");

    /* Zero-length validation */
    assert(Buffer_Sum(samples, 0U, &sum)
           == PTR_INVALID_LENGTH);

    puts("Zero Length Test         : PASSED");

    /* Overflow and underflow validation */
    const int32_t positive[] = {INT32_MAX, 1};
    const int32_t negative[] = {INT32_MIN, -1};

    assert(Buffer_Sum(positive, 2U, &sum)
           == PTR_OVERFLOW);

    assert(sum == 150);

    assert(Buffer_Sum(negative, 2U, &sum)
           == PTR_OVERFLOW);

    puts("Overflow Test            : PASSED");

    /* Output preservation */
    assert(output == 1000 && sum == 150);

    assert(sensor1 == 750 && sensor2 == 200);

    puts("Output Preservation Test : PASSED");

    puts("\nConst-Correct Status: COMPLETED");

    return 0;
}