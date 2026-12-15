#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <assert.h>

/* Arithmetic status codes */
typedef enum
{
    ARITH_SUCCESS,
    ARITH_OVERFLOW,
    ARITH_NULL_POINTER

} ArithmeticStatus_t;

/* Safe unsigned multiplication */
ArithmeticStatus_t Safe_Multiply(uint32_t a,
                                 uint32_t b,
                                 uint32_t *result)
{
    /* Validate output pointer */
    if (result == NULL)
        return ARITH_NULL_POINTER;

    /* Check overflow before multiplication */
    if ((b != 0U) && (a > UINT32_MAX / b))
        return ARITH_OVERFLOW;

    /* Perform safe multiplication */
    *result = a * b;

    return ARITH_SUCCESS;
}

/* Common test function */
static void Test(const char *label,
                 uint32_t a, uint32_t b,
                 ArithmeticStatus_t expected,
                 uint32_t expected_result)
{
    uint32_t result = 123U;

    ArithmeticStatus_t status =
        Safe_Multiply(a, b, &result);

    assert(status == expected);

    printf("%-20s: ", label);

    if (status == ARITH_SUCCESS)
    {
        assert(result == expected_result);

        printf("SUCCESS, Result = %" PRIu32 "\n",
               result);
    }
    else
    {
        /* Verify result preservation */
        assert(result == 123U);

        printf("OVERFLOW\n");
    }
}

/* Main function */
int main(void)
{
    printf("--- Checked Unsigned Multiplication ---\n\n");

    Test("100 * 200", 100U, 200U,
         ARITH_SUCCESS, 20000U);

    Test("50000 * 50000", 50000U, 50000U,
         ARITH_SUCCESS, UINT32_C(2500000000));

    Test("65535 * 65535", 65535U, 65535U,
         ARITH_SUCCESS, UINT32_C(4294836225));

    Test("65536 * 65536", 65536U, 65536U,
         ARITH_OVERFLOW, 0U);

    Test("UINT32_MAX * 1", UINT32_MAX, 1U,
         ARITH_SUCCESS, UINT32_MAX);

    Test("UINT32_MAX * 2", UINT32_MAX, 2U,
         ARITH_OVERFLOW, 0U);

    Test("UINT32_MAX * 0", UINT32_MAX, 0U,
         ARITH_SUCCESS, 0U);

    Test("0 * UINT32_MAX", 0U, UINT32_MAX,
         ARITH_SUCCESS, 0U);

    Test("0 * 0", 0U, 0U,
         ARITH_SUCCESS, 0U);

    Test("1 * 1", 1U, 1U,
         ARITH_SUCCESS, 1U);

    /* NULL pointer validation */
    ArithmeticStatus_t status =
        Safe_Multiply(10U, 20U, NULL);

    assert(status == ARITH_NULL_POINTER);

    printf("\nNULL Pointer Test        : PASSED\n");
    printf("Result Preservation Test : PASSED\n");

    printf("\nChecked Multiplication Status: COMPLETED\n");

    return 0;
}