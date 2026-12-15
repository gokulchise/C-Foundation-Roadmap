#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <assert.h>

/* Pointer operation status codes */
typedef enum
{
    PTR_SUCCESS,
    PTR_NULL_POINTER

} PointerStatus_t;

/* Safely read a value through a pointer */
PointerStatus_t Pointer_Read(const int32_t *source,
                             int32_t *output)
{
    if ((source == NULL) || (output == NULL))
        return PTR_NULL_POINTER;

    *output = *source;

    return PTR_SUCCESS;
}

/* Safely write a value through a pointer */
PointerStatus_t Pointer_Write(int32_t *destination,
                              int32_t value)
{
    if (destination == NULL)
        return PTR_NULL_POINTER;

    *destination = value;

    return PTR_SUCCESS;
}

/* Safely copy a value between pointers */
PointerStatus_t Pointer_Copy(const int32_t *source,
                             int32_t *destination)
{
    return Pointer_Read(source, destination);
}

/* Convert status code to string */
static const char *Status_Name(PointerStatus_t status)
{
    return (status == PTR_SUCCESS) 
           ? "SUCCESS" : "NULL_POINTER";
}

/* Main function */
int main(void)
{
    int32_t sensor_value = 250;
    int32_t output = 0;
    int32_t copied_value = 0;

    int32_t *sensor_ptr = &sensor_value;
    int32_t *null_ptr = NULL;

    PointerStatus_t status;

    printf("--- Safe Pointer Operations ---\n\n");

    printf("Initial Sensor Value : %" PRId32 "\n",
           sensor_value);

    /* 1. Read operation */
    status = Pointer_Read(sensor_ptr, &output);

    assert(status == PTR_SUCCESS && output == 250);

    printf("\nRead Operation:\n");
    printf("Status               : %s\n",
           Status_Name(status));

    printf("Output               : %" PRId32 "\n",
           output);

    /* 2. Write operation */
    status = Pointer_Write(sensor_ptr, 500);

    assert(status == PTR_SUCCESS && sensor_value == 500);

    printf("\nWrite Operation:\n");
    printf("Status               : %s\n",
           Status_Name(status));

    printf("Updated Sensor Value : %" PRId32 "\n",
           sensor_value);

    /* 3. Copy operation */
    status = Pointer_Copy(sensor_ptr, &copied_value);

    assert(status == PTR_SUCCESS && copied_value == 500);

    printf("\nCopy Operation:\n");
    printf("Status               : %s\n",
           Status_Name(status));

    printf("Copied Value         : %" PRId32 "\n",
           copied_value);

    /* 4. Boundary tests */
    printf("\n--- Boundary Tests ---\n\n");

    /* NULL source tests */
    assert(Pointer_Read(null_ptr, &output)
           == PTR_NULL_POINTER);

    assert(Pointer_Copy(null_ptr, &copied_value)
           == PTR_NULL_POINTER);

    printf("NULL Source Test      : PASSED\n");

    /* NULL destination tests */
    assert(Pointer_Write(null_ptr, 100)
           == PTR_NULL_POINTER);

    assert(Pointer_Copy(sensor_ptr, null_ptr)
           == PTR_NULL_POINTER);

    printf("NULL Destination Test : PASSED\n");

    /* NULL output test */
    assert(Pointer_Read(sensor_ptr, null_ptr)
           == PTR_NULL_POINTER);

    printf("NULL Output Test      : PASSED\n");

    /* Self-copy test */
    assert(Pointer_Copy(sensor_ptr, sensor_ptr)
           == PTR_SUCCESS);

    assert(sensor_value == 500);

    printf("Self Copy Test        : PASSED\n");

    /* Output preservation test */
    assert(output == 250 && copied_value == 500);

    printf("Preservation Test     : PASSED\n");

    printf("\nSafe Pointer Status: COMPLETED\n");

    return 0;
}
