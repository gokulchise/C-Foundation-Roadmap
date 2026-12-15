#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdlib.h>
#include <assert.h>

/* Memory operation status codes */
typedef enum
{
    MEMORY_SUCCESS,
    MEMORY_NULL_POINTER,
    MEMORY_ALLOCATION_FAILED,
    MEMORY_ALREADY_ALLOCATED

} MemoryStatus_t;

/* Return a copy of an automatic local value */
int32_t Sensor_GetByValue(void)
{
    int32_t value = 250;

    return value;
}

/* Write into caller-owned memory */
MemoryStatus_t Sensor_GetByOutput(int32_t *output)
{
    if (output == NULL)
        return MEMORY_NULL_POINTER;

    *output = Sensor_GetByValue();

    return MEMORY_SUCCESS;
}

/* Return the address of a persistent object */
const int32_t *Sensor_GetStatic(void)
{
    static const int32_t value = 500;

    return &value;
}

/* Allocate and initialize an integer */
MemoryStatus_t Memory_Allocate(int32_t **ptr,
                               int32_t value)
{
    if (ptr == NULL)
        return MEMORY_NULL_POINTER;

    if (*ptr != NULL)
        return MEMORY_ALREADY_ALLOCATED;

    int32_t *temp = malloc(sizeof(*temp));

    if (temp == NULL)
        return MEMORY_ALLOCATION_FAILED;

    *temp = value;
    *ptr = temp;

    return MEMORY_SUCCESS;
}

/* Release owned memory and reset pointer */
MemoryStatus_t Memory_Release(int32_t **ptr)
{
    if (ptr == NULL)
        return MEMORY_NULL_POINTER;

    free(*ptr);

    *ptr = NULL;

    return MEMORY_SUCCESS;
}

/* Main function */
int main(void)
{
    int32_t sensor_value = 250;
    int32_t output = 0;

    int32_t *dynamic_value = NULL;
    const int32_t *static_ptr = NULL;

    MemoryStatus_t status;

    puts("--- Object Lifetime and Dangling Pointers ---\n");

    /* 1. Safe value access */
    puts("--- Safe Value Access ---\n");

    int32_t value = Sensor_GetByValue();

    assert(value == sensor_value);

    printf("Return by Value       : %" PRId32 "\n",
           value);

    status = Sensor_GetByOutput(&output);

    assert(status == MEMORY_SUCCESS && output == 250);

    printf("Caller-Owned Output   : %" PRId32 "\n",
           output);

    static_ptr = Sensor_GetStatic();

    assert(static_ptr != NULL && *static_ptr == 500);
    assert(static_ptr == Sensor_GetStatic());

    printf("Static Object Value   : %" PRId32 "\n",
           *static_ptr);

    /* 2. Dynamic memory allocation */
    puts("\n--- Dynamic Memory Operations ---\n");

    status = Memory_Allocate(&dynamic_value, 750);

    if (status != MEMORY_SUCCESS)
    {
        fputs("Memory allocation failed\n", stderr);

        return EXIT_FAILURE;
    }

    puts("Memory Allocation     : SUCCESS");

    printf("Allocated Value       : %" PRId32 "\n",
           *dynamic_value);

    assert(*dynamic_value == 750);

    /* 3. Repeated allocation test */
    int32_t *original = dynamic_value;

    status = Memory_Allocate(&dynamic_value, 999);

    assert(status == MEMORY_ALREADY_ALLOCATED);

    assert(dynamic_value == original &&
           *dynamic_value == 750);

    puts("Repeated Allocation   : ALREADY_ALLOCATED");

    /* Clear the non-owning alias before release */
    original = NULL;

    /* 4. Release dynamically allocated memory */
    status = Memory_Release(&dynamic_value);

    assert(status == MEMORY_SUCCESS &&
           dynamic_value == NULL);

    puts("Memory Release        : SUCCESS");
    puts("Pointer After Release : NULL");

    /* 5. Verification */
    puts("\n--- Verification ---\n");

    assert(value == 250);

    puts("Return by Value Test     : PASSED");

    assert(output == 250);

    puts("Caller-Owned Memory Test : PASSED");

    assert(*static_ptr == 500);

    puts("Static Lifetime Test     : PASSED");

    /* NULL pointer validation */
    assert(Sensor_GetByOutput(NULL)
           == MEMORY_NULL_POINTER);

    assert(Memory_Allocate(NULL, 100)
           == MEMORY_NULL_POINTER);

    assert(Memory_Release(NULL)
           == MEMORY_NULL_POINTER);

    puts("NULL Pointer Test        : PASSED");

    puts("Repeated Allocation Test : PASSED");

    /* Repeated release validation */
    status = Memory_Release(&dynamic_value);

    assert(status == MEMORY_SUCCESS &&
           dynamic_value == NULL);

    puts("Repeated Release Test    : PASSED");

    /* State preservation validation */
    assert(sensor_value == 250 &&
           output == 250 &&
           *static_ptr == 500);

    puts("State Preservation Test  : PASSED");

    puts("\nObject Lifetime Status: COMPLETED");

    return EXIT_SUCCESS;
}