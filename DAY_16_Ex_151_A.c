/*

Exercise 151: 
	Union Memory Layout and Shared Storage
Difficulty: 
	Intermediate to Advanced
Concepts: 
	Unions, shared memory, member addresses, alignment, active members and object representation.


1. Objective
	Develop a C program to understand how union members share the same memory, compare structure and union sizes, and inspect the byte representation of stored data.

*/

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <inttypes.h>
#include <limits.h>
#include <string.h>
#include <stdlib.h>

typedef struct
{
    uint8_t value8;
    uint16_t value16;
    uint32_t value32;
} SensorStruct_t;

typedef union
{
    uint8_t value8;
    uint16_t value16;
    uint32_t value32;
} SensorUnion_t;

typedef enum
{
    STATUS_SUCCESS,
    STATUS_NULL_POINTER
} Status_t;

_Static_assert(CHAR_BIT == 8, "Requires 8-bit bytes");
_Static_assert(sizeof(SensorUnion_t) >= sizeof(uint32_t),
               "Insufficient union storage");

Status_t Union_Write8(SensorUnion_t *data, uint8_t value)
{
    if (data == NULL)
        return STATUS_NULL_POINTER;

    memset(data, 0, sizeof(*data));
    data->value8 = value;
    return STATUS_SUCCESS;
}

Status_t Union_Write16(SensorUnion_t *data, uint16_t value)
{
    if (data == NULL)
        return STATUS_NULL_POINTER;

    memset(data, 0, sizeof(*data));
    data->value16 = value;
    return STATUS_SUCCESS;
}

Status_t Union_Write32(SensorUnion_t *data, uint32_t value)
{
    if (data == NULL)
        return STATUS_NULL_POINTER;

    memset(data, 0, sizeof(*data));
    data->value32 = value;
    return STATUS_SUCCESS;
}

Status_t Union_PrintAddresses(const SensorUnion_t *data)
{
    if (data == NULL)
        return STATUS_NULL_POINTER;

    printf("Union Address   : %p\n", (void *)data);
    printf("value8 Address  : %p\n", (void *)&data->value8);
    printf("value16 Address : %p\n", (void *)&data->value16);
    printf("value32 Address : %p\n", (void *)&data->value32);

    return STATUS_SUCCESS;
}

Status_t Union_PrintBytes(const SensorUnion_t *data)
{
    if (data == NULL)
        return STATUS_NULL_POINTER;

    const unsigned char *bytes = (const unsigned char *)data;

    for (size_t i = 0U; i < sizeof(*data); ++i)
        printf("Byte %zu : 0x%02X\n", i, (unsigned)bytes[i]);

    return STATUS_SUCCESS;
}

void Union_CompareMemory(void)
{
    size_t s = sizeof(SensorStruct_t);
    size_t u = sizeof(SensorUnion_t);

    printf("Structure Size      : %zu bytes\n", s);
    printf("Union Size          : %zu bytes\n", u);
    printf("Structure Alignment : %zu bytes\n",
           _Alignof(SensorStruct_t));
    printf("Union Alignment     : %zu bytes\n",
           _Alignof(SensorUnion_t));

    if (s >= u)
    {
        printf("Memory Saved        : %zu bytes\n", s - u);
        printf("Memory Reduction    : %.2f%%\n",
               100.0 * (double)(s - u) / (double)s);
    }
    else
        printf("Memory Increase     : %zu bytes\n", u - s);
}

#define CHECK(c) do { \
    if (!(c)) { \
        fprintf(stderr, "Check failed at line %d: %s\n", \
                __LINE__, #c); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

int main(void)
{
    SensorUnion_t data = {0};
    uint8_t data8 = 0xABU;
    uint16_t data16 = 0x1234U;
    uint32_t data32 = UINT32_C(0x12345678);

    puts("--- Union Memory Layout and Shared Storage ---");
    puts("\n--- Memory Comparison ---\n");
    Union_CompareMemory();

    puts("\n--- Union Member Offsets ---\n");
    printf("value8  : %zu\n", offsetof(SensorUnion_t, value8));
    printf("value16 : %zu\n", offsetof(SensorUnion_t, value16));
    printf("value32 : %zu\n", offsetof(SensorUnion_t, value32));

    CHECK(offsetof(SensorUnion_t, value8) == 0U);
    CHECK(offsetof(SensorUnion_t, value16) == 0U);
    CHECK(offsetof(SensorUnion_t, value32) == 0U);

    puts("\n--- Union Member Addresses ---\n");
    CHECK(Union_PrintAddresses(&data) == STATUS_SUCCESS);
    CHECK((const void *)&data == (const void *)&data.value8);
    CHECK((const void *)&data == (const void *)&data.value16);
    CHECK((const void *)&data == (const void *)&data.value32);
    puts("\nShared Address  : CONFIRMED");

    puts("\n--- Write 8-bit Value ---\n");
    CHECK(Union_Write8(&data, data8) == STATUS_SUCCESS);
    CHECK(data.value8 == data8);
    printf("Active Member : value8\nStored Value  : 0x%02X\n",
           (unsigned)data.value8);

    puts("\n--- Write 16-bit Value ---\n");
    CHECK(Union_Write16(&data, data16) == STATUS_SUCCESS);
    CHECK(data.value16 == data16);
    printf("Active Member : value16\nStored Value  : 0x%04X\n",
           (unsigned)data.value16);

    puts("\n--- Write 32-bit Value ---\n");
    CHECK(Union_Write32(&data, data32) == STATUS_SUCCESS);
    CHECK(data.value32 == data32);
    printf("Active Member : value32\nStored Value  : 0x%08" PRIX32 "\n",
           data.value32);

    puts("\n--- Raw Memory Representation ---\n");
    CHECK(Union_PrintBytes(&data) == STATUS_SUCCESS);
    CHECK(memcmp(&data, &data32, sizeof(data32)) == 0);

    /* Verify size and alignment without hardcoding ABI details. */
    CHECK(sizeof(data) >= sizeof(uint8_t));
    CHECK(sizeof(data) >= sizeof(uint16_t));
    CHECK(sizeof(data) >= sizeof(uint32_t));
    CHECK(_Alignof(SensorUnion_t) >= _Alignof(uint8_t));
    CHECK(_Alignof(SensorUnion_t) >= _Alignof(uint16_t));
    CHECK(_Alignof(SensorUnion_t) >= _Alignof(uint32_t));
    CHECK(sizeof(data) % _Alignof(SensorUnion_t) == 0U);

    /* Maximum-value tests. Read only the last-written member. */
    CHECK(Union_Write8(&data, UINT8_MAX) == STATUS_SUCCESS);
    CHECK(data.value8 == UINT8_MAX);
    CHECK(Union_Write16(&data, UINT16_MAX) == STATUS_SUCCESS);
    CHECK(data.value16 == UINT16_MAX);
    CHECK(Union_Write32(&data, UINT32_MAX) == STATUS_SUCCESS);
    CHECK(data.value32 == UINT32_MAX);

    /* NULL-pointer tests. */
    CHECK(Union_Write8(NULL, 0U) == STATUS_NULL_POINTER);
    CHECK(Union_Write16(NULL, 0U) == STATUS_NULL_POINTER);
    CHECK(Union_Write32(NULL, 0U) == STATUS_NULL_POINTER);
    CHECK(Union_PrintAddresses(NULL) == STATUS_NULL_POINTER);
    CHECK(Union_PrintBytes(NULL) == STATUS_NULL_POINTER);

    puts("\nAll union checks: PASSED");
    puts("Union Memory Status: COMPLETED");
    return EXIT_SUCCESS;
}
