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

/* Assign a new target to a pointer */
PointerStatus_t Pointer_Assign(int32_t **ptr,
                               int32_t *target)
{
    if (ptr == NULL || target == NULL)
        return PTR_NULL_POINTER;

    *ptr = target;

    return PTR_SUCCESS;
}

/* Update the value through a double pointer */
PointerStatus_t Pointer_UpdateValue(int32_t **ptr,
                                    int32_t value)
{
    if (ptr == NULL || *ptr == NULL)
        return PTR_NULL_POINTER;

    **ptr = value;

    return PTR_SUCCESS;
}

/* Swap two pointer addresses */
PointerStatus_t Pointer_Swap(int32_t **ptr1,
                             int32_t **ptr2)
{
    if (ptr1 == NULL || ptr2 == NULL)
        return PTR_NULL_POINTER;

    int32_t *temp = *ptr1;

    *ptr1 = *ptr2;
    *ptr2 = temp;

    return PTR_SUCCESS;
}

/* Reset a pointer to NULL */
PointerStatus_t Pointer_Reset(int32_t **ptr)
{
    if (ptr == NULL)
        return PTR_NULL_POINTER;

    *ptr = NULL;

    return PTR_SUCCESS;
}

/* Display pointer information safely */
static void PrintPointer(const char *name,
                         const int32_t *ptr)
{
    if (ptr == NULL)
        printf("%s -> NULL\n", name);
    else
        printf("%s -> %" PRId32 "\n", name, *ptr);
}

/* Main function */
int main(void)
{
    int32_t sensor1 = 100;
    int32_t sensor2 = 200;

    int32_t *ptr1 = &sensor1;
    int32_t *ptr2 = &sensor2;

    puts("--- Double Pointer Operations ---\n");

    /* 1. Initial pointer values */
    puts("Initial Values:");

    PrintPointer("ptr1", ptr1);
    PrintPointer("ptr2", ptr2);

    /* 2. Assign a new target */
    assert(Pointer_Assign(&ptr1, &sensor2)
           == PTR_SUCCESS);

    assert(ptr1 == &sensor2);

    puts("\nAfter Assigning ptr1 to sensor2:");

    PrintPointer("ptr1", ptr1);

    /* 3. Update the original integer value */
    assert(Pointer_UpdateValue(&ptr1, 500)
           == PTR_SUCCESS);

    assert(sensor1 == 100 && sensor2 == 500);

    puts("\nAfter Updating Value to 500:");

    printf("sensor1 = %" PRId32 "\n", sensor1);
    printf("sensor2 = %" PRId32 "\n", sensor2);

    /* 4. Restore and swap pointers */
    assert(Pointer_Assign(&ptr1, &sensor1)
           == PTR_SUCCESS);

    assert(Pointer_Swap(&ptr1, &ptr2)
           == PTR_SUCCESS);

    assert(ptr1 == &sensor2 && ptr2 == &sensor1);

    puts("\nAfter Restoring ptr1 and Swapping Pointers:");

    PrintPointer("ptr1", ptr1);
    PrintPointer("ptr2", ptr2);

    /* 5. Reset pointer */
    assert(Pointer_Reset(&ptr1) == PTR_SUCCESS);

    assert(ptr1 == NULL && sensor2 == 500);

    puts("\nAfter Resetting ptr1:");

    PrintPointer("ptr1", ptr1);
    PrintPointer("ptr2", ptr2);

    /* 6. Boundary tests */
    puts("\n--- Boundary Tests ---\n");

    /* NULL outer pointer validation */
    assert(Pointer_Assign(NULL, &sensor1)
           == PTR_NULL_POINTER);

    assert(Pointer_UpdateValue(NULL, 999)
           == PTR_NULL_POINTER);

    assert(Pointer_Swap(NULL, &ptr2)
           == PTR_NULL_POINTER);

    assert(Pointer_Swap(&ptr2, NULL)
           == PTR_NULL_POINTER);

    assert(Pointer_Reset(NULL)
           == PTR_NULL_POINTER);

    puts("NULL Outer Pointer Test : PASSED");

    /* NULL inner pointer validation */
    assert(Pointer_UpdateValue(&ptr1, 999)
           == PTR_NULL_POINTER);

    assert(Pointer_Reset(&ptr1) == PTR_SUCCESS);

    puts("NULL Inner Pointer Test : PASSED");

    /* NULL target validation */
    assert(Pointer_Assign(&ptr2, NULL)
           == PTR_NULL_POINTER);

    assert(ptr2 == &sensor1);

    puts("NULL Target Test        : PASSED");

    /* Self-swap validation */
    assert(Pointer_Swap(&ptr2, &ptr2)
           == PTR_SUCCESS);

    assert(ptr2 == &sensor1);

    puts("Self Swap Test          : PASSED");

    /* Swapping with a NULL inner pointer */
    assert(Pointer_Swap(&ptr1, &ptr2)
           == PTR_SUCCESS);

    assert(ptr1 == &sensor1 && ptr2 == NULL);

    assert(Pointer_Swap(&ptr1, &ptr2)
           == PTR_SUCCESS);

    puts("NULL Swap Test          : PASSED");

    /* Pointer and value preservation */
    assert(ptr1 == NULL && ptr2 == &sensor1);

    assert(sensor1 == 100 && sensor2 == 500);

    puts("Preservation Test       : PASSED");

    puts("\nDouble Pointer Status: COMPLETED");

    return 0;
}