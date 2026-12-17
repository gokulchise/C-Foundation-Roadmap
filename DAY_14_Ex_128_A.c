#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <assert.h>

/* Intentionally incorrect macros */
#define BAD_SQUARE(x) x * x
#define BAD_ADD(a, b) a + b
#define BAD_MULTIPLY(a, b) a * b

/* Correctly parenthesized macros */
#define SQUARE(x) ((x) * (x))
#define ADD(a, b) ((a) + (b))
#define SUBTRACT(a, b) ((a) - (b))
#define MULTIPLY(a, b) ((a) * (b))

#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define MAX(a, b) (((a) > (b)) ? (a) : (b))

#define CLAMP(value, min, max) \
    MIN(MAX((value), (min)), (max))

/* Demonstrate operator precedence */
void Macro_DemonstratePrecedence(void)
{
    puts("--- Operator Precedence Demonstration ---\n");

    printf("BAD_SQUARE(3 + 2)      : %u\n",
           BAD_SQUARE(3U + 2U));

    printf("SQUARE(3 + 2)          : %u\n",
           SQUARE(3U + 2U));

    printf("BAD_ADD(10, 5) * 2     : %u\n",
           BAD_ADD(10U, 5U) * 2U);

    printf("ADD(10, 5) * 2         : %u\n",
           ADD(10U, 5U) * 2U);

    printf("BAD_MULTIPLY(2 + 3, 4) : %u\n",
           BAD_MULTIPLY(2U + 3U, 4U));

    printf("MULTIPLY(2 + 3, 4)     : %u\n",
           MULTIPLY(2U + 3U, 4U));

    /* Verify precedence results */
    assert((BAD_SQUARE(3U + 2U)) == 11U);
    assert(SQUARE(3U + 2U) == 25U);

    assert((BAD_ADD(10U, 5U) * 2U) == 20U);
    assert(ADD(10U, 5U) * 2U == 30U);

    assert((BAD_MULTIPLY(2U + 3U, 4U)) == 14U);
    assert(MULTIPLY(2U + 3U, 4U) == 20U);
}

/* Test arithmetic macros */
void Macro_TestArithmetic(void)
{
    uint32_t a = 10U, b = 5U, c = 2U;

    puts("\n--- Arithmetic Operations ---\n");

    printf("Addition       : %" PRIu32 "\n", ADD(a, b));

    printf("Subtraction    : %" PRIu32 "\n",
           SUBTRACT(a, b));

    printf("Multiplication : %" PRIu32 "\n",
           MULTIPLY(a, b));

    printf("Square         : %" PRIu32 "\n", SQUARE(a));

    printf("Minimum        : %" PRIu32 "\n", MIN(a, b));

    printf("Maximum        : %" PRIu32 "\n", MAX(a, b));

    /* Arithmetic tests */
    assert(ADD(a, b) == 15U);
    assert(SUBTRACT(a, b) == 5U);
    assert(MULTIPLY(a, b) == 50U);
    assert(SQUARE(a) == 100U);

    /* Expression and nested macro tests */
    assert(SUBTRACT(a, 3U + c) == 5U);
    assert(SQUARE(ADD(c, 3U)) == 25U);
    assert(MULTIPLY(ADD(a, b), c) == 30U);

    /* Minimum and maximum tests */
    assert(MIN(a, b) == 5U);
    assert(MAX(a, b) == 10U);

    assert(MIN(a, a) == a && MAX(a, a) == a);

    assert(MIN(a + c, b * c) == 10U);
}

/* Test clamp macro */
void Macro_TestClamp(void)
{
    puts("\n--- Clamp Operations ---\n");

    printf("CLAMP(5, 10, 100)   : %u\n",
           CLAMP(5U, 10U, 100U));

    printf("CLAMP(50, 10, 100)  : %u\n",
           CLAMP(50U, 10U, 100U));

    printf("CLAMP(150, 10, 100) : %u\n",
           CLAMP(150U, 10U, 100U));

    /* Clamp boundary tests */
    assert(CLAMP(5U, 10U, 100U) == 10U);
    assert(CLAMP(10U, 10U, 100U) == 10U);
    assert(CLAMP(50U, 10U, 100U) == 50U);
    assert(CLAMP(100U, 10U, 100U) == 100U);
    assert(CLAMP(150U, 10U, 100U) == 100U);

    /* Equal limits test */
    assert(CLAMP(50U, 20U, 20U) == 20U);

    /* Nested macro test */
    assert(CLAMP(ADD(80U, 40U), 10U, 100U) == 100U);
}

/* Main function */
int main(void)
{
    puts("--- Function-Like Macros and Operator Precedence ---\n");

    Macro_DemonstratePrecedence();

    Macro_TestArithmetic();

    Macro_TestClamp();

    puts("\n--- Verification ---\n");

    puts("Arithmetic Test          : PASSED");
    puts("Operator Precedence Test : PASSED");
    puts("Nested Macro Test        : PASSED");
    puts("Minimum/Maximum Test     : PASSED");
    puts("Clamp Boundary Test      : PASSED");

    puts("\nFunction-Like Macro Status: COMPLETED");

    return 0;
}