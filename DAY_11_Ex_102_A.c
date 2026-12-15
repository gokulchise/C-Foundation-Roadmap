#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <assert.h>

/* Arithmetic status codes */
typedef enum
{
    ARITH_SUCCESS,
    ARITH_OVERFLOW,
    ARITH_UNDERFLOW,
    ARITH_NULL_POINTER

} ArithmeticStatus_t;

/* Safe signed addition */
ArithmeticStatus_t Safe_Add(int32_t a,
                            int32_t b,
                            int32_t *result)
{
    if (result == NULL)
        return ARITH_NULL_POINTER;

    /* Check overflow */
    if ((b > 0) && (a > INT32_MAX - b))
        return ARITH_OVERFLOW;

    /* Check underflow */
    if ((b < 0) && (a < INT32_MIN - b))
        return ARITH_UNDERFLOW;

    *result = a + b;

    return ARITH_SUCCESS;
}

/* Safe signed subtraction */
ArithmeticStatus_t Safe_Subtract(int32_t a,
                                 int32_t b,
                                 int32_t *result)
{
    if (result == NULL)
        return ARITH_NULL_POINTER;

    /* Check overflow */
    if ((b < 0) && (a > INT32_MAX + b))
        return ARITH_OVERFLOW;

    /* Check underflow */
    if ((b > 0) && (a < INT32_MIN + b))
        return ARITH_UNDERFLOW;

    *result = a - b;

    return ARITH_SUCCESS;
}

/* Common test function */
static void Test(
    const char *label,
    ArithmeticStatus_t (*operation)(int32_t,
                                    int32_t,
                                    int32_t *),
    int32_t a,
    int32_t b,
    ArithmeticStatus_t expected,
    int32_t expected_result)
{
    int32_t result = 123;

    ArithmeticStatus_t status =
        operation(a, b, &result);

    assert(status == expected);

    printf("%-20s: ", label);

    if (status == ARITH_SUCCESS)
    {
        assert(result == expected_result);

        printf("SUCCESS, Result = %" PRId32 "\n",
               result);
    }
    else
    {
        /* Verify previous result is preserved */
        assert(result == 123);

        printf("%s\n",
               status == ARITH_OVERFLOW
               ? "OVERFLOW" : "UNDERFLOW");
    }
}

/* Main function */
int main(void)
{
    printf("--- Checked Signed Addition ---\n\n");

    Test("1000 + 2000", Safe_Add,
         1000, 2000, ARITH_SUCCESS, 3000);

    Test("-1000 + 500", Safe_Add,
         -1000, 500, ARITH_SUCCESS, -500);

    Test("INT32_MAX + 1", Safe_Add,
         INT32_MAX, 1, ARITH_OVERFLOW, 0);

    Test("INT32_MIN + (-1)", Safe_Add,
         INT32_MIN, -1, ARITH_UNDERFLOW, 0);

    Test("INT32_MAX + 0", Safe_Add,
         INT32_MAX, 0, ARITH_SUCCESS, INT32_MAX);

    Test("INT32_MIN + MAX", Safe_Add,
         INT32_MIN, INT32_MAX, ARITH_SUCCESS, -1);

    Test("0 + 0", Safe_Add,
         0, 0, ARITH_SUCCESS, 0);

    printf("\n--- Checked Signed Subtraction ---\n\n");

    Test("2000 - 1000", Safe_Subtract,
         2000, 1000, ARITH_SUCCESS, 1000);

    Test("1000 - 2000", Safe_Subtract,
         1000, 2000, ARITH_SUCCESS, -1000);

    Test("INT32_MAX - (-1)", Safe_Subtract,
         INT32_MAX, -1, ARITH_OVERFLOW, 0);

    Test("INT32_MIN - 1", Safe_Subtract,
         INT32_MIN, 1, ARITH_UNDERFLOW, 0);

    Test("INT32_MIN - MIN", Safe_Subtract,
         INT32_MIN, INT32_MIN, ARITH_SUCCESS, 0);

    Test("0 - INT32_MIN", Safe_Subtract,
         0, INT32_MIN, ARITH_OVERFLOW, 0);

    /* NULL pointer validation */
    assert(Safe_Add(1, 2, NULL)
           == ARITH_NULL_POINTER);

    assert(Safe_Subtract(1, 2, NULL)
           == ARITH_NULL_POINTER);

    printf("\nNULL Pointer Test        : PASSED\n");
    printf("Result Preservation Test : PASSED\n");

    printf("\nChecked Arithmetic Status: COMPLETED\n");

    return 0;
}