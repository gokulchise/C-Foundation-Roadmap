#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <stddef.h>
#include <assert.h>

/* Pointer operation status codes */
typedef enum
{
    PTR_SUCCESS,
    PTR_NULL_POINTER,
    PTR_OUT_OF_BOUNDS

} PointerStatus_t;

/* Safely read an array element */
PointerStatus_t Array_Read(const int32_t *array,
                           size_t length,
                           int32_t index,
                           int32_t *output)
{
    /* Validate pointers */
    if (array == NULL || output == NULL)
        return PTR_NULL_POINTER;

    /* Validate array index */
    if (index < 0 ||
        (uintmax_t)index >= (uintmax_t)length)
    {
        return PTR_OUT_OF_BOUNDS;
    }

    /* Read using pointer arithmetic */
    *output = *(array + (size_t)index);

    return PTR_SUCCESS;
}

/* Safely write an array element */
PointerStatus_t Array_Write(int32_t *array,
                            size_t length,
                            int32_t index,
                            int32_t value)
{
    /* Validate pointer */
    if (array == NULL)
        return PTR_NULL_POINTER;

    /* Validate array index */
    if (index < 0 ||
        (uintmax_t)index >= (uintmax_t)length)
    {
        return PTR_OUT_OF_BOUNDS;
    }

    /* Write using pointer arithmetic */
    *(array + (size_t)index) = value;

    return PTR_SUCCESS;
}

/* Display array elements */
static void PrintArray(const int32_t *array,
                       size_t length)
{
    for (size_t i = 0U; i < length; i++)
    {
        printf(" %" PRId32, *(array + i));
    }

    printf("\n");
}

/* Main function */
int main(void)
{
    int32_t samples[] = {100, 200, 300, 400, 500};

    size_t length = sizeof(samples) / sizeof(samples[0]);

    const int32_t indices[] = {2, 4, 5, -1};

    int32_t output = 0;

    PointerStatus_t status;

    printf("--- Safe Pointer Arithmetic ---\n\n");

    printf("Original Array:");
    PrintArray(samples, length);

    /* 1. Read operation tests */
    for (size_t i = 0U;
         i < sizeof(indices) / sizeof(indices[0]);
         i++)
    {
        status = Array_Read(samples, length,
                            indices[i], &output);

        printf("Read Index %-2" PRId32 " : ",
               indices[i]);

        if (status == PTR_SUCCESS)
        {
            printf("SUCCESS, Value = %" PRId32 "\n",
                   output);
        }
        else
        {
            printf("OUT_OF_BOUNDS\n");
        }
    }

    /* 2. Write operation tests */
    status = Array_Write(samples, length, 2, 999);

    assert(status == PTR_SUCCESS);

    printf("\nWrite Index 2 : SUCCESS, Value = %" PRId32 "\n",
           *(samples + 2));

    status = Array_Write(samples, length, 5, 999);

    assert(status == PTR_OUT_OF_BOUNDS);

    printf("Write Index 5 : OUT_OF_BOUNDS\n");

    printf("\nUpdated Array:");
    PrintArray(samples, length);

    /* 3. Boundary tests */
    printf("\n--- Boundary Tests ---\n\n");

    /* NULL pointer validation */
    assert(Array_Read(NULL, length, 0, &output)
           == PTR_NULL_POINTER);

    assert(Array_Read(samples, length, 0, NULL)
           == PTR_NULL_POINTER);

    assert(Array_Write(NULL, length, 0, 999)
           == PTR_NULL_POINTER);

    printf("NULL Pointer Test        : PASSED\n");

    /* Zero-length validation */
    assert(Array_Read(samples, 0U, 0, &output)
           == PTR_OUT_OF_BOUNDS);

    assert(Array_Write(samples, 0U, 0, 999)
           == PTR_OUT_OF_BOUNDS);

    printf("Zero Length Test         : PASSED\n");

    /* Output preservation test */
    assert(Array_Read(samples, length, 5, &output)
           == PTR_OUT_OF_BOUNDS);

    assert(Array_Read(samples, length, -1, &output)
           == PTR_OUT_OF_BOUNDS);

    assert(output == 500);

    printf("Output Preservation Test : PASSED\n");

    /* Array preservation test */
    assert(Array_Write(samples, length, -1, 999)
           == PTR_OUT_OF_BOUNDS);

    const int32_t expected[] = {
        100, 200, 999, 400, 500
    };

    for (size_t i = 0U; i < length; i++)
    {
        assert(*(samples + i) == *(expected + i));
    }

    printf("Array Preservation Test  : PASSED\n");

    /* First element validation */
    assert(Array_Read(samples, length, 0, &output)
           == PTR_SUCCESS);

    assert(output == 100);

    printf("\nSafe Pointer Arithmetic Status: COMPLETED\n");

    return 0;
}