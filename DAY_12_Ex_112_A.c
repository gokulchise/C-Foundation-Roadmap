#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <stddef.h>
#include <string.h>
#include <assert.h>

/* Generic operation status codes */
typedef enum
{
    GENERIC_SUCCESS,
    GENERIC_NULL_POINTER,
    GENERIC_INVALID_SIZE,
    GENERIC_OUT_OF_BOUNDS,
    GENERIC_OVERFLOW

} GenericStatus_t;

/* Callback function type */
typedef void (*PrintCallback_t)(const void *data);

/* Generic memory copy */
GenericStatus_t Generic_Copy(void *destination,
                             size_t destination_size,
                             const void *source,
                             size_t source_size)
{
    if (destination == NULL || source == NULL)
        return GENERIC_NULL_POINTER;

    if (source_size == 0U || source_size > destination_size)
        return GENERIC_INVALID_SIZE;

    memmove(destination, source, source_size);

    return GENERIC_SUCCESS;
}

/* Common array parameter validation */
static GenericStatus_t Validate_Array(const void *array,
                                      size_t length,
                                      size_t element_size)
{
    if (array == NULL)
        return GENERIC_NULL_POINTER;

    if (length == 0U || element_size == 0U)
        return GENERIC_INVALID_SIZE;

    /* Prevent multiplication overflow */
    if (length > SIZE_MAX / element_size)
        return GENERIC_OVERFLOW;

    return GENERIC_SUCCESS;
}

/* Access an element from a generic array */
GenericStatus_t Generic_GetElement(const void *array,
                                   size_t length,
                                   size_t element_size,
                                   size_t index,
                                   const void **result)
{
    if (result == NULL)
        return GENERIC_NULL_POINTER;

    GenericStatus_t status =
        Validate_Array(array, length, element_size);

    if (status != GENERIC_SUCCESS)
        return status;

    if (index >= length)
        return GENERIC_OUT_OF_BOUNDS;

    /* Byte-wise pointer arithmetic */
    const unsigned char *base = array;

    *result = base + index * element_size;

    return GENERIC_SUCCESS;
}

/* Print a generic array using a callback */
GenericStatus_t Generic_PrintArray(const void *array,
                                   size_t length,
                                   size_t element_size,
                                   PrintCallback_t print_callback)
{
    if (print_callback == NULL)
        return GENERIC_NULL_POINTER;

    GenericStatus_t status =
        Validate_Array(array, length, element_size);

    if (status != GENERIC_SUCCESS)
        return status;

    const unsigned char *base = array;

    for (size_t i = 0U; i < length; ++i)
    {
        if (i != 0U)
            putchar(' ');

        print_callback(base + i * element_size);
    }

    putchar('\n');

    return GENERIC_SUCCESS;
}

/* uint16_t-specific print callback */
static void Print_U16(const void *data)
{
    printf("%u", (unsigned int)*(const uint16_t *)data);
}

/* Main function */
int main(void)
{
    uint8_t status = 25U;
    uint16_t adc_value = 2048U;
    uint32_t counter = 100000U;
    float temperature = 36.5f;

    uint8_t copy8 = 0U;
    uint16_t copy16 = 0U;
    uint32_t copy32 = 0U;
    float copy_float = 0.0f;

    const uint16_t samples[] = {100, 200, 300, 400, 500};

    size_t length = sizeof(samples) / sizeof(samples[0]);

    const void *element = NULL;

    puts("--- Void Pointers and Generic Data Access ---\n");

    /* 1. Generic copy operations */
    puts("Generic Copy Operations:\n");

    assert(Generic_Copy(&copy8, sizeof(copy8),
                        &status, sizeof(status))
           == GENERIC_SUCCESS);

    assert(Generic_Copy(&copy16, sizeof(copy16),
                        &adc_value, sizeof(adc_value))
           == GENERIC_SUCCESS);

    assert(Generic_Copy(&copy32, sizeof(copy32),
                        &counter, sizeof(counter))
           == GENERIC_SUCCESS);

    assert(Generic_Copy(&copy_float, sizeof(copy_float),
                        &temperature, sizeof(temperature))
           == GENERIC_SUCCESS);

    assert(copy8 == status && copy16 == adc_value &&
           copy32 == counter && copy_float == temperature);

    printf("uint8_t Value  : %u\n", (unsigned int)copy8);
    printf("uint16_t Value : %u\n", (unsigned int)copy16);
    printf("uint32_t Value : %" PRIu32 "\n", copy32);
    printf("float Value    : %.2f\n", (double)copy_float);

    /* 2. Generic array access */
    puts("\nGeneric Array Access:\n");

    const size_t indices[] = {0U, 2U, 4U};

    for (size_t i = 0U; i < 3U; ++i)
    {
        size_t index = indices[i];

        assert(Generic_GetElement(samples, length,
                                  sizeof(samples[0]), index,
                                  &element)
               == GENERIC_SUCCESS);

        assert(element == &samples[index]);

        printf("Index %zu : %u\n", index,
               (unsigned int)*(const uint16_t *)element);
    }

    assert(Generic_GetElement(samples, length,
                              sizeof(samples[0]), 5U,
                              &element)
           == GENERIC_OUT_OF_BOUNDS);

    puts("Index 5 : OUT_OF_BOUNDS");

    /* 3. Generic array printing */
    puts("\nGeneric Array Printing:\n");

    assert(Generic_PrintArray(samples, length,
                              sizeof(samples[0]), Print_U16)
           == GENERIC_SUCCESS);

    /* 4. Boundary tests */
    puts("\n--- Boundary Tests ---\n");

    /* NULL pointer validation */
    assert(Generic_Copy(NULL, sizeof(copy8),
                        &status, sizeof(status))
           == GENERIC_NULL_POINTER);

    assert(Generic_Copy(&copy8, sizeof(copy8),
                        NULL, sizeof(status))
           == GENERIC_NULL_POINTER);

    assert(Generic_GetElement(NULL, length,
                              sizeof(samples[0]), 0U,
                              &element)
           == GENERIC_NULL_POINTER);

    assert(Generic_GetElement(samples, length,
                              sizeof(samples[0]), 0U,
                              NULL)
           == GENERIC_NULL_POINTER);

    assert(Generic_PrintArray(NULL, length,
                              sizeof(samples[0]), Print_U16)
           == GENERIC_NULL_POINTER);

    puts("NULL Pointer Test        : PASSED");

    /* NULL callback validation */
    assert(Generic_PrintArray(samples, length,
                              sizeof(samples[0]), NULL)
           == GENERIC_NULL_POINTER);

    puts("NULL Callback Test       : PASSED");

    /* Zero-size validation */
    assert(Generic_Copy(&copy8, sizeof(copy8),
                        &status, 0U)
           == GENERIC_INVALID_SIZE);

    assert(Generic_GetElement(samples, length,
                              0U, 0U, &element)
           == GENERIC_INVALID_SIZE);

    puts("Zero Size Test           : PASSED");

    /* Zero-length validation */
    assert(Generic_GetElement(samples, 0U,
                              sizeof(samples[0]), 0U,
                              &element)
           == GENERIC_INVALID_SIZE);

    puts("Zero Length Test         : PASSED");

    /* Insufficient destination capacity */
    assert(Generic_Copy(&copy8, sizeof(copy8),
                        &counter, sizeof(counter))
           == GENERIC_INVALID_SIZE);

    puts("Insufficient Buffer Test : PASSED");

    /* Multiplication overflow validation */
    assert(Generic_GetElement(samples, SIZE_MAX,
                              2U, 0U, &element)
           == GENERIC_OVERFLOW);

    assert(Generic_PrintArray(samples, SIZE_MAX,
                              2U, Print_U16)
           == GENERIC_OVERFLOW);

    puts("Offset Overflow Test     : PASSED");

    /* Overlapping memory copy */
    char buffer[] = "ABCDE";

    assert(Generic_Copy(buffer + 1, sizeof(buffer) - 1U,
                        buffer, 4U)
           == GENERIC_SUCCESS);

    assert(strcmp(buffer, "AABCD") == 0);

    puts("Overlapping Copy Test    : PASSED");

    /* Output preservation */
    assert(copy8 == 25U && element == &samples[4]);

    puts("Output Preservation Test : PASSED");

    puts("\nGeneric Data Access Status: COMPLETED");

    return 0;
}
