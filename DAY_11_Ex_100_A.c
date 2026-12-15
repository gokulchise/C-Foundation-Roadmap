
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <assert.h>

/* Conversion status codes */
typedef enum
{
    CONVERT_SUCCESS,
    CONVERT_OUT_OF_RANGE,
    CONVERT_NULL_POINTER

} ConvertStatus_t;

/* Convert uint32_t to uint8_t */
ConvertStatus_t Convert_U32ToU8(uint32_t input,
                               uint8_t *output)
{
    if (output == NULL)
        return CONVERT_NULL_POINTER;

    if (input > UINT8_MAX)
        return CONVERT_OUT_OF_RANGE;

    *output = (uint8_t)input;

    return CONVERT_SUCCESS;
}

/* Convert uint32_t to uint16_t */
ConvertStatus_t Convert_U32ToU16(uint32_t input,
                                uint16_t *output)
{
    if (output == NULL)
        return CONVERT_NULL_POINTER;

    if (input > UINT16_MAX)
        return CONVERT_OUT_OF_RANGE;

    *output = (uint16_t)input;

    return CONVERT_SUCCESS;
}

/* Convert int32_t to int16_t */
ConvertStatus_t Convert_S32ToS16(int32_t input,
                                int16_t *output)
{
    if (output == NULL)
        return CONVERT_NULL_POINTER;

    if (input < INT16_MIN || input > INT16_MAX)
        return CONVERT_OUT_OF_RANGE;

    *output = (int16_t)input;

    return CONVERT_SUCCESS;
}

/* Convert int32_t to uint16_t */
ConvertStatus_t Convert_S32ToU16(int32_t input,
                                uint16_t *output)
{
    if (output == NULL)
        return CONVERT_NULL_POINTER;

    if (input < 0 || input > (int32_t)UINT16_MAX)
        return CONVERT_OUT_OF_RANGE;

    *output = (uint16_t)input;

    return CONVERT_SUCCESS;
}

/* Verify and display conversion results */
static void CheckResult(intmax_t input,
                        ConvertStatus_t status,
                        ConvertStatus_t expected,
                        intmax_t before,
                        intmax_t after)
{
    assert(status == expected);

    if (status == CONVERT_SUCCESS)
    {
        assert(after == input);

        printf("%" PRIdMAX ": SUCCESS, Output = %" PRIdMAX "\n",
               input, after);
    }
    else
    {
        /* Verify output preservation */
        assert(after == before);

        printf("%" PRIdMAX ": OUT_OF_RANGE\n", input);
    }
}

/* Main function */
int main(void)
{
    const uint32_t u8_inputs[] = {
        100U, 255U, 256U, 300U
    };

    const uint32_t u16_inputs[] = {
        50000U, 65535U, 65536U
    };

    const int32_t s16_inputs[] = {
        -1000, -32768, 32767, 32768, -32769
    };

    const int32_t su16_inputs[] = {
        1000, 65535, -1, 65536
    };

    uint8_t u8 = 0U;
    uint16_t u16 = 0U;
    int16_t s16 = 0;

    ConvertStatus_t status;

    printf("--- Checked Narrowing Conversions ---\n");

    /* Test uint32_t to uint8_t */
    printf("\nuint32_t -> uint8_t:\n");

    for (size_t i = 0;
         i < sizeof(u8_inputs) / sizeof(u8_inputs[0]);
         i++)
    {
        uint8_t before = u8;

        status = Convert_U32ToU8(u8_inputs[i], &u8);

        CheckResult(u8_inputs[i], status,
                    i < 2U ? CONVERT_SUCCESS
                           : CONVERT_OUT_OF_RANGE,
                    before, u8);
    }

    /* Test uint32_t to uint16_t */
    printf("\nuint32_t -> uint16_t:\n");

    for (size_t i = 0;
         i < sizeof(u16_inputs) / sizeof(u16_inputs[0]);
         i++)
    {
        uint16_t before = u16;

        status = Convert_U32ToU16(u16_inputs[i], &u16);

        CheckResult(u16_inputs[i], status,
                    i < 2U ? CONVERT_SUCCESS
                           : CONVERT_OUT_OF_RANGE,
                    before, u16);
    }

    /* Test int32_t to int16_t */
    printf("\nint32_t -> int16_t:\n");

    for (size_t i = 0;
         i < sizeof(s16_inputs) / sizeof(s16_inputs[0]);
         i++)
    {
        int16_t before = s16;

        status = Convert_S32ToS16(s16_inputs[i], &s16);

        CheckResult(s16_inputs[i], status,
                    i < 3U ? CONVERT_SUCCESS
                           : CONVERT_OUT_OF_RANGE,
                    before, s16);
    }

    /* Test int32_t to uint16_t */
    printf("\nint32_t -> uint16_t:\n");

    for (size_t i = 0;
         i < sizeof(su16_inputs) / sizeof(su16_inputs[0]);
         i++)
    {
        uint16_t before = u16;

        status = Convert_S32ToU16(su16_inputs[i], &u16);

        CheckResult(su16_inputs[i], status,
                    i < 2U ? CONVERT_SUCCESS
                           : CONVERT_OUT_OF_RANGE,
                    before, u16);
    }

    /* NULL pointer validation tests */
    assert(Convert_U32ToU8(100U, NULL)
           == CONVERT_NULL_POINTER);

    assert(Convert_U32ToU16(100U, NULL)
           == CONVERT_NULL_POINTER);

    assert(Convert_S32ToS16(-100, NULL)
           == CONVERT_NULL_POINTER);

    assert(Convert_S32ToU16(100, NULL)
           == CONVERT_NULL_POINTER);

    printf("\nNULL Pointer Test       : PASSED\n");
    printf("Output Preservation Test: PASSED\n");

    printf("\nChecked Conversion Status: COMPLETED\n");

    return 0;
}