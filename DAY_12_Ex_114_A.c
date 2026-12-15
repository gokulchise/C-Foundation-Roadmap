
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <stddef.h>
#include <string.h>
#include <assert.h>

/* Type operation status codes */
typedef enum
{
    TYPE_SUCCESS,
    TYPE_NULL_POINTER,
    TYPE_INVALID_SIZE

} TypeStatus_t;

/* Copy the object representation of a float */
TypeStatus_t Float_ToBits(const float *value,
                          uint32_t *result)
{
    if (value == NULL || result == NULL)
        return TYPE_NULL_POINTER;

    if (sizeof(*value) != sizeof(*result))
        return TYPE_INVALID_SIZE;

    memcpy(result, value, sizeof(*result));

    return TYPE_SUCCESS;
}

/* Reinterpret integer bits as a float */
TypeStatus_t Bits_ToFloat(const uint32_t *bits,
                          float *result)
{
    if (bits == NULL || result == NULL)
        return TYPE_NULL_POINTER;

    if (sizeof(*bits) != sizeof(*result))
        return TYPE_INVALID_SIZE;

    memcpy(result, bits, sizeof(*result));

    return TYPE_SUCCESS;
}

/* Copy integer bytes in native memory order */
TypeStatus_t Integer_ToBytes(const uint32_t *value,
                             uint8_t *buffer,
                             size_t buffer_size)
{
    if (value == NULL || buffer == NULL)
        return TYPE_NULL_POINTER;

    if (buffer_size < sizeof(*value))
        return TYPE_INVALID_SIZE;

    memcpy(buffer, value, sizeof(*value));

    return TYPE_SUCCESS;
}

/* Main function */
int main(void)
{
    float temperature = 25.5f;

    uint32_t raw_bits = UINT32_C(0x3F800000);
    uint32_t register_value = UINT32_C(0x12345678);

    uint32_t bits = 0U;
    float decoded = 0.0f;
    uint8_t bytes[4] = {0};

    puts("--- Strict Aliasing and Type Reinterpretation ---\n");

    /* 1. Float to integer bits */
    assert(Float_ToBits(&temperature, &bits)
           == TYPE_SUCCESS);

    assert(bits == UINT32_C(0x41CC0000));

    printf("Float to Integer Bits:\n");
    printf("Float Value     : %.2f\n", (double)temperature);
    printf("Bit Pattern     : 0x%08" PRIX32 "\n", bits);

    /* 2. Integer bits to float */
    assert(Bits_ToFloat(&raw_bits, &decoded)
           == TYPE_SUCCESS);

    assert(decoded == 1.0f);

    printf("\nInteger Bits to Float:\n");
    printf("Bit Pattern     : 0x%08" PRIX32 "\n", raw_bits);
    printf("Float Value     : %.2f\n", (double)decoded);

    /* 3. Integer to individual bytes */
    assert(Integer_ToBytes(&register_value, bytes,
                           sizeof(bytes)) == TYPE_SUCCESS);

    printf("\nInteger to Bytes:\n");
    printf("Integer Value   : 0x%08" PRIX32 "\n\n",
           register_value);

    for (size_t i = 0U; i < sizeof(bytes); ++i)
    {
        printf("Byte %zu          : 0x%02X\n",
               i, (unsigned int)bytes[i]);
    }

    /* 4. Boundary tests */
    puts("\n--- Boundary Tests ---\n");

    /* NULL pointer validation */
    assert(Float_ToBits(NULL, &bits)
           == TYPE_NULL_POINTER);

    assert(Float_ToBits(&temperature, NULL)
           == TYPE_NULL_POINTER);

    assert(Bits_ToFloat(NULL, &decoded)
           == TYPE_NULL_POINTER);

    assert(Bits_ToFloat(&raw_bits, NULL)
           == TYPE_NULL_POINTER);

    assert(Integer_ToBytes(NULL, bytes, sizeof(bytes))
           == TYPE_NULL_POINTER);

    assert(Integer_ToBytes(&register_value, NULL,
                           sizeof(bytes)) == TYPE_NULL_POINTER);

    puts("NULL Pointer Test        : PASSED");

    /* Invalid buffer size validation */
    const uint32_t replacement = 0U;

    assert(Integer_ToBytes(&replacement, bytes, 3U)
           == TYPE_INVALID_SIZE);

    puts("Invalid Buffer Size Test : PASSED");

    /* Float -> Integer -> Float round-trip tests */
    const float samples[] = {
        25.5f, 1.0f, -1.0f, 0.0f
    };

    const uint32_t expected[] = {
        0x41CC0000U, 0x3F800000U,
        0xBF800000U, 0x00000000U
    };

    for (size_t i = 0U;
         i < sizeof(samples) / sizeof(samples[0]); ++i)
    {
        uint32_t test_bits = 0U;
        float restored = 0.0f;

        assert(Float_ToBits(&samples[i], &test_bits)
               == TYPE_SUCCESS);

        assert(test_bits == expected[i]);

        assert(Bits_ToFloat(&test_bits, &restored)
               == TYPE_SUCCESS);

        assert(restored == samples[i]);
    }

    puts("Round Trip Test          : PASSED");

    /* Output preservation validation */
    const uint8_t expected_bytes[] = {
        0x78, 0x56, 0x34, 0x12
    };

    assert(bits == UINT32_C(0x41CC0000));
    assert(decoded == 1.0f);

    assert(memcmp(bytes, expected_bytes,
                  sizeof(bytes)) == 0);

    puts("Output Preservation Test : PASSED");

    puts("\nType Reinterpretation Status: COMPLETED");

    return 0;
}
