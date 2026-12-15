#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <limits.h>
#include <assert.h>

#define BIT_WIDTH (sizeof(uint32_t) * CHAR_BIT)

/* Shift operation status codes */
typedef enum
{
    SHIFT_SUCCESS,
    SHIFT_INVALID_COUNT,
    SHIFT_OVERFLOW,
    SHIFT_NULL_POINTER

} ShiftStatus_t;

/* Safe left shift */
ShiftStatus_t Safe_LeftShift(uint32_t value,
                             int32_t shift,
                             uint32_t *result)
{
    if (result == NULL)
        return SHIFT_NULL_POINTER;

    /* Validate shift count */
    if (shift < 0 || (uint32_t)shift >= BIT_WIDTH)
        return SHIFT_INVALID_COUNT;

    /* Detect overflow before shifting */
    if (value > (UINT32_MAX >> shift))
        return SHIFT_OVERFLOW;

    *result = value << shift;

    return SHIFT_SUCCESS;
}

/* Safe right shift */
ShiftStatus_t Safe_RightShift(uint32_t value,
                              int32_t shift,
                              uint32_t *result)
{
    if (result == NULL)
        return SHIFT_NULL_POINTER;

    /* Validate shift count */
    if (shift < 0 || (uint32_t)shift >= BIT_WIDTH)
        return SHIFT_INVALID_COUNT;

    *result = value >> shift;

    return SHIFT_SUCCESS;
}

/* Generate a single-bit mask */
ShiftStatus_t Bit_CreateMask(int32_t position,
                             uint32_t *mask)
{
    return Safe_LeftShift(UINT32_C(1), position, mask);
}

/* Verify and display operation result */
static void CheckResult(ShiftStatus_t status,
                        ShiftStatus_t expected,
                        uint32_t result,
                        uint32_t expected_result)
{
    assert(status == expected);

    if (status == SHIFT_SUCCESS)
    {
        assert(result == expected_result);

        printf("SUCCESS, Result = 0x%08" PRIX32 "\n",
               result);
    }
    else
    {
        /* Verify output preservation */
        assert(result == UINT32_C(0x12345678));

        printf("%s\n", status == SHIFT_OVERFLOW ?
               "OVERFLOW" : "INVALID_COUNT");
    }
}

/* Common shift test function */
static void TestShift(uint32_t value,
                      int32_t shift,
                      uint8_t left,
                      ShiftStatus_t expected,
                      uint32_t expected_result)
{
    uint32_t result = UINT32_C(0x12345678);

    ShiftStatus_t status;

    if (left != 0U)
        status = Safe_LeftShift(value, shift, &result);
    else
        status = Safe_RightShift(value, shift, &result);

    printf("0x%08" PRIX32 " %s %" PRId32 " : ",
           value, left ? "<<" : ">>", shift);

    CheckResult(status, expected,
                result, expected_result);
}

/* Main function */
int main(void)
{
    /* Left shift tests */
    printf("--- Safe Left Shift ---\n\n");

    TestShift(0x0FU, 4, 1U,
              SHIFT_SUCCESS, 0xF0U);

    TestShift(1U, 31, 1U,
              SHIFT_SUCCESS, UINT32_C(0x80000000));

    TestShift(UINT32_C(0x80000000), 1, 1U,
              SHIFT_OVERFLOW, 0U);

    TestShift(1U, 32, 1U,
              SHIFT_INVALID_COUNT, 0U);

    TestShift(1U, -1, 1U,
              SHIFT_INVALID_COUNT, 0U);

    TestShift(1U, 0, 1U,
              SHIFT_SUCCESS, 1U);

    TestShift(0U, 31, 1U,
              SHIFT_SUCCESS, 0U);

    TestShift(UINT32_MAX, 1, 1U,
              SHIFT_OVERFLOW, 0U);

    /* Right shift tests */
    printf("\n--- Safe Right Shift ---\n\n");

    TestShift(0xF0U, 4, 0U,
              SHIFT_SUCCESS, 0x0FU);

    TestShift(UINT32_C(0x80000000), 31, 0U,
              SHIFT_SUCCESS, 1U);

    TestShift(UINT32_MAX, 32, 0U,
              SHIFT_INVALID_COUNT, 0U);

    TestShift(UINT32_MAX, 31, 0U,
              SHIFT_SUCCESS, 1U);

    TestShift(1U, -1, 0U,
              SHIFT_INVALID_COUNT, 0U);

    TestShift(UINT32_MAX, 0, 0U,
              SHIFT_SUCCESS, UINT32_MAX);

    /* Bit mask generation tests */
    printf("\n--- Bit Mask Generation ---\n\n");

    const int32_t positions[] = {
        0, 7, 15, 31, 32, -1
    };

    const uint32_t expected_masks[] = {
        1U, 0x80U, 0x8000U,
        UINT32_C(0x80000000), 0U, 0U
    };

    for (size_t i = 0U;
         i < sizeof(positions) / sizeof(positions[0]);
         i++)
    {
        uint32_t mask = UINT32_C(0x12345678);

        ShiftStatus_t status =
            Bit_CreateMask(positions[i], &mask);

        printf("Bit %" PRId32 " : ", positions[i]);

        CheckResult(status,
                    i < 4U ? SHIFT_SUCCESS
                           : SHIFT_INVALID_COUNT,
                    mask, expected_masks[i]);
    }

    /* NULL pointer validation */
    assert(Safe_LeftShift(1U, 1, NULL)
           == SHIFT_NULL_POINTER);

    assert(Safe_RightShift(1U, 1, NULL)
           == SHIFT_NULL_POINTER);

    assert(Bit_CreateMask(1, NULL)
           == SHIFT_NULL_POINTER);

    printf("\nNULL Pointer Test        : PASSED\n");
    printf("Result Preservation Test : PASSED\n");

    printf("\nSafe Shift Status: COMPLETED\n");

    return 0;
}