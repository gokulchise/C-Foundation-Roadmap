
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <assert.h>

/* Demonstrate unsafe comparisons */
void DemonstrateUnsafeComparison(void)
{
    int32_t a = -10, c = 100, e = -1;
    uint32_t b = 20U, d = 200U, f = UINT32_MAX;

    printf("--- Unsafe Comparison ---\n\n");

    printf("-10 < 20          : %s\n",
           a < b ? "TRUE" : "FALSE");

    printf("Converted -10     : %" PRIu32 "\n",
           (uint32_t)a);

    printf("100 < 200         : %s\n",
           c < d ? "TRUE" : "FALSE");

    printf("-1 == UINT32_MAX  : %s\n",
           e == f ? "TRUE" : "FALSE");
}

/* Safe signed and unsigned comparison */
int8_t SafeCompare(int32_t signed_value,
                   uint32_t unsigned_value)
{
    /* Any negative value is smaller */
    if (signed_value < 0)
    {
        return -1;
    }

    /* Convert only nonnegative values */
    uint32_t converted = (uint32_t)signed_value;

    if (converted < unsigned_value)
    {
        return -1;
    }

    if (converted > unsigned_value)
    {
        return 1;
    }

    return 0;
}

/* Demonstrate and test safe comparisons */
void DemonstrateSafeComparison(void)
{
    const struct
    {
        int32_t s;
        uint32_t u;
        int8_t expected;

    } tests[] = {
        {-10,       20U,         -1},
        {100,       200U,        -1},
        {-1,        UINT32_MAX,  -1},
        {200,       100U,         1},
        {100,       100U,         0},
        {0,         0U,           0},
        {INT32_MIN, 0U,          -1},
        {INT32_MAX, UINT32_MAX,  -1}
    };

    printf("\n--- Safe Comparison ---\n\n");

    for (size_t i = 0U;
         i < sizeof(tests) / sizeof(tests[0]);
         i++)
    {
        int8_t result = SafeCompare(tests[i].s,
                                   tests[i].u);

        printf("Compare(%" PRId32 ", %" PRIu32 "): %d\n",
               tests[i].s,
               tests[i].u,
               (int)result);

        /* Verify expected result */
        assert(result == tests[i].expected);
    }
}

/* Main function */
int main(void)
{
    DemonstrateUnsafeComparison();

    DemonstrateSafeComparison();

    printf("\nSafe Comparison Status: COMPLETED\n");

    return 0;
}
