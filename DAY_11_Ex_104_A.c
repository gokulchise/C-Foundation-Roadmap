#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <assert.h>

/* Arithmetic status codes */
typedef enum
{
    ARITH_SUCCESS,
    ARITH_DIVIDE_BY_ZERO,
    ARITH_OVERFLOW,
    ARITH_NULL_POINTER,
    ARITH_INVALID_PARAMETER

} ArithmeticStatus_t;

/* Common arithmetic validation */
static ArithmeticStatus_t ValidateDivision(int32_t a,
                                           int32_t b)
{
    if (b == 0)
        return ARITH_DIVIDE_BY_ZERO;

    if ((a == INT32_MIN) && (b == -1))
        return ARITH_OVERFLOW;

    return ARITH_SUCCESS;
}

/* Safe signed division */
ArithmeticStatus_t Safe_Divide(int32_t a,
                               int32_t b,
                               int32_t *result)
{
    if (result == NULL)
        return ARITH_NULL_POINTER;

    ArithmeticStatus_t status = ValidateDivision(a, b);

    if (status == ARITH_SUCCESS)
        *result = a / b;

    return status;
}

/* Safe signed remainder */
ArithmeticStatus_t Safe_Remainder(int32_t a,
                                  int32_t b,
                                  int32_t *result)
{
    if (result == NULL)
        return ARITH_NULL_POINTER;

    ArithmeticStatus_t status = ValidateDivision(a, b);

    if (status == ARITH_SUCCESS)
        *result = a % b;

    return status;
}

/* Calculate quotient and remainder */
ArithmeticStatus_t Safe_DivMod(int32_t a,
                               int32_t b,
                               int32_t *quotient,
                               int32_t *remainder)
{
    /* Validate output pointers */
    if ((quotient == NULL) || (remainder == NULL))
        return ARITH_NULL_POINTER;

    /* Reject identical output pointers */
    if (quotient == remainder)
        return ARITH_INVALID_PARAMETER;

    /* Validate arithmetic operation */
    ArithmeticStatus_t status = ValidateDivision(a, b);

    if (status != ARITH_SUCCESS)
        return status;

    *quotient = a / b;
    *remainder = a % b;

    return ARITH_SUCCESS;
}

/* Test all three arithmetic interfaces */
static void Test(const char *label,
                 int32_t a,
                 int32_t b,
                 ArithmeticStatus_t expected,
                 int32_t expected_q,
                 int32_t expected_r)
{
    int32_t q = 123, r = 456;
    int32_t q_single = 123, r_single = 456;

    ArithmeticStatus_t status =
        Safe_DivMod(a, b, &q, &r);

    ArithmeticStatus_t div_status =
        Safe_Divide(a, b, &q_single);

    ArithmeticStatus_t rem_status =
        Safe_Remainder(a, b, &r_single);

    /* Verify returned status codes */
    assert(status == expected);
    assert(div_status == expected);
    assert(rem_status == expected);

    printf("%-16s: ", label);

    if (status == ARITH_SUCCESS)
    {
        assert(q == expected_q && r == expected_r);
        assert(q_single == q && r_single == r);

        printf("Quotient = %" PRId32
               ", Remainder = %" PRId32 "\n", q, r);
    }
    else
    {
        /* Verify output preservation */
        assert(q == 123 && r == 456);
        assert(q_single == 123 && r_single == 456);

        printf("%s\n",
               status == ARITH_DIVIDE_BY_ZERO
               ? "DIVIDE_BY_ZERO" : "OVERFLOW");
    }
}

/* Main function */
int main(void)
{
    printf("--- Safe Signed Division and Remainder ---\n\n");

    Test("17 / 5", 17, 5,
         ARITH_SUCCESS, 3, 2);

    Test("-17 / 5", -17, 5,
         ARITH_SUCCESS, -3, -2);

    Test("17 / -5", 17, -5,
         ARITH_SUCCESS, -3, 2);

    Test("-17 / -5", -17, -5,
         ARITH_SUCCESS, 3, -2);

    Test("0 / 5", 0, 5,
         ARITH_SUCCESS, 0, 0);

    Test("100 / 0", 100, 0,
         ARITH_DIVIDE_BY_ZERO, 0, 0);

    Test("INT32_MIN / -1", INT32_MIN, -1,
         ARITH_OVERFLOW, 0, 0);

    Test("INT32_MIN / 1", INT32_MIN, 1,
         ARITH_SUCCESS, INT32_MIN, 0);

    int32_t value = 123;

    /* NULL pointer validation tests */
    assert(Safe_Divide(17, 5, NULL)
           == ARITH_NULL_POINTER);

    assert(Safe_Remainder(17, 5, NULL)
           == ARITH_NULL_POINTER);

    assert(Safe_DivMod(17, 5, NULL, &value)
           == ARITH_NULL_POINTER);

    assert(Safe_DivMod(17, 5, &value, NULL)
           == ARITH_NULL_POINTER);

    assert(value == 123);

    /* Identical output pointer test */
    assert(Safe_DivMod(17, 5, &value, &value)
           == ARITH_INVALID_PARAMETER);

    assert(value == 123);

    printf("\nNULL Pointer Test        : PASSED\n");
    printf("Result Preservation Test : PASSED\n");
    printf("Identical Pointer Test   : PASSED\n");

    printf("\nSafe Division Status: COMPLETED\n");

    return 0;
}
