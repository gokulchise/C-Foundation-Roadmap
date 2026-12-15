#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <inttypes.h>
#include <assert.h>

/* Memory operation status codes */
typedef enum
{
    MEM_SUCCESS,
    MEM_NULL_POINTER,
    MEM_INVALID_ALIGNMENT,
    MEM_OUT_OF_BOUNDS

} MemoryStatus_t;

/* Check memory address alignment */
MemoryStatus_t Memory_IsAligned(const void *address,
                                size_t alignment,
                                bool *result)
{
    if (address == NULL || result == NULL)
        return MEM_NULL_POINTER;

    /* Alignment must be a nonzero power of two */
    if (alignment == 0U ||
        (alignment & (alignment - 1U)) != 0U)
    {
        return MEM_INVALID_ALIGNMENT;
    }

    *result = ((uintptr_t)address % alignment) == 0U;

    return MEM_SUCCESS;
}

/* Safely read a 16-bit little-endian value */
MemoryStatus_t Memory_ReadU16LE(const uint8_t *buffer,
                                size_t length,
                                size_t offset,
                                uint16_t *result)
{
    if (buffer == NULL || result == NULL)
        return MEM_NULL_POINTER;

    /* Validate buffer boundaries */
    if (offset > length || length - offset < 2U)
        return MEM_OUT_OF_BOUNDS;

    /* Byte-wise decoding */
    *result = (uint16_t)(
        (uint32_t)buffer[offset] |
        ((uint32_t)buffer[offset + 1U] << 8));

    return MEM_SUCCESS;
}

/* Safely read a 32-bit little-endian value */
MemoryStatus_t Memory_ReadU32LE(const uint8_t *buffer,
                                size_t length,
                                size_t offset,
                                uint32_t *result)
{
    if (buffer == NULL || result == NULL)
        return MEM_NULL_POINTER;

    /* Validate buffer boundaries */
    if (offset > length || length - offset < 4U)
        return MEM_OUT_OF_BOUNDS;

    /* Byte-wise decoding */
    *result = (uint32_t)buffer[offset] |
              ((uint32_t)buffer[offset + 1U] << 8) |
              ((uint32_t)buffer[offset + 2U] << 16) |
              ((uint32_t)buffer[offset + 3U] << 24);

    return MEM_SUCCESS;
}

/* Main function */
int main(void)
{
    _Alignas(4) _Alignas(uint32_t) uint8_t buffer[] = {
        0xAA, 0x34, 0x12, 0x78,
        0x56, 0x34, 0x12, 0x55
    };

    const size_t length = sizeof(buffer);

    uint16_t value16 = 0U;
    uint32_t value32 = 0U;
    bool aligned = false;

    puts("--- Memory Alignment and Unaligned Access ---\n");

    /* 1. Display natural alignment */
    printf("Natural uint16_t alignment: %zu\n",
           _Alignof(uint16_t));

    printf("Natural uint32_t alignment: %zu\n",
           _Alignof(uint32_t));

    /* 2. Check address alignment */
    puts("\nAlignment Check (4-byte alignment):\n");

    for (size_t i = 0U; i <= 4U; ++i)
    {
        assert(Memory_IsAligned(buffer + i, 4U, &aligned)
               == MEM_SUCCESS);

        assert(aligned == (i % 4U == 0U));

        printf("Offset %zu : %s\n", i,
               aligned ? "ALIGNED" : "UNALIGNED");
    }

    /* 3. Safe memory reading */
    puts("\n--- Safe Memory Reading ---\n");

    assert(Memory_ReadU16LE(buffer, length, 1U, &value16)
           == MEM_SUCCESS);

    assert(value16 == UINT16_C(0x1234));

    printf("16-bit Read at Offset 1:\n");

    printf("Value = 0x%04" PRIX16 " (%" PRIu16 ")\n\n",
           value16, value16);

    assert(Memory_ReadU32LE(buffer, length, 3U, &value32)
           == MEM_SUCCESS);

    assert(value32 == UINT32_C(0x12345678));

    printf("32-bit Read at Offset 3:\n");

    printf("Value = 0x%08" PRIX32 " (%" PRIu32 ")\n\n",
           value32, value32);

    /* 4. Out-of-bounds tests */
    assert(Memory_ReadU16LE(buffer, length, 7U, &value16)
           == MEM_OUT_OF_BOUNDS);

    puts("16-bit Read at Offset 7 : OUT_OF_BOUNDS");

    assert(Memory_ReadU32LE(buffer, length, 5U, &value32)
           == MEM_OUT_OF_BOUNDS);

    puts("32-bit Read at Offset 5 : OUT_OF_BOUNDS");

    /* 5. Boundary tests */
    puts("\n--- Boundary Tests ---\n");

    /* NULL pointer validation */
    assert(Memory_IsAligned(NULL, 4U, &aligned)
           == MEM_NULL_POINTER);

    assert(Memory_IsAligned(buffer, 4U, NULL)
           == MEM_NULL_POINTER);

    assert(Memory_ReadU16LE(NULL, length, 0U, &value16)
           == MEM_NULL_POINTER);

    assert(Memory_ReadU16LE(buffer, length, 0U, NULL)
           == MEM_NULL_POINTER);

    assert(Memory_ReadU32LE(NULL, length, 0U, &value32)
           == MEM_NULL_POINTER);

    assert(Memory_ReadU32LE(buffer, length, 0U, NULL)
           == MEM_NULL_POINTER);

    puts("NULL Pointer Test        : PASSED");

    /* Invalid alignment validation */
    assert(Memory_IsAligned(buffer, 0U, &aligned)
           == MEM_INVALID_ALIGNMENT);

    assert(Memory_IsAligned(buffer, 3U, &aligned)
           == MEM_INVALID_ALIGNMENT);

    puts("Invalid Alignment Test   : PASSED");

    /* Zero-length validation */
    assert(Memory_ReadU16LE(buffer, 0U, 0U, &value16)
           == MEM_OUT_OF_BOUNDS);

    assert(Memory_ReadU32LE(buffer, 0U, 0U, &value32)
           == MEM_OUT_OF_BOUNDS);

    puts("Zero Length Test         : PASSED");

    /* Extreme offset validation */
    assert(Memory_ReadU16LE(buffer, length, SIZE_MAX, &value16)
           == MEM_OUT_OF_BOUNDS);

    assert(Memory_ReadU32LE(buffer, length, SIZE_MAX, &value32)
           == MEM_OUT_OF_BOUNDS);

    puts("Extreme Offset Test      : PASSED");

    /* Output preservation validation */
    assert(value16 == UINT16_C(0x1234));
    assert(value32 == UINT32_C(0x12345678));
    assert(aligned == true);

    puts("Output Preservation Test : PASSED");

    puts("\nSafe Memory Access Status: COMPLETED");

    return 0;
}
