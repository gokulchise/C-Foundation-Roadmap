#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <assert.h>

#define FACTORIAL_MAX_INPUT 12U

/* Status codes */
typedef enum
{
    STACK_SUCCESS,
    STACK_INVALID_INPUT,
    STACK_NULL_POINTER

} StackStatus_t;

/* Nested Function C */
void Function_C(void)
{
    uint32_t local_c = 300U;

    puts("Entering Function_C");

    printf("Local C: %" PRIu32 " | Address: %p\n",
           local_c, (void *)&local_c);

    puts("Exiting Function_C");
}

/* Nested Function B */
void Function_B(void)
{
    uint32_t local_b = 200U;

    puts("Entering Function_B");

    printf("Local B: %" PRIu32 " | Address: %p\n",
           local_b, (void *)&local_b);

    Function_C();

    puts("Exiting Function_B");
}

/* Nested Function A */
void Function_A(void)
{
    uint32_t local_a = 100U;

    puts("Entering Function_A");

    printf("Local A: %" PRIu32 " | Address: %p\n",
           local_a, (void *)&local_a);

    Function_B();

    puts("Exiting Function_A");
}

/* Private recursive factorial helper */
static uint32_t Recursive_Helper(uint32_t number)
{
    if (number <= 1U)
        return 1U;

    return number * Recursive_Helper(number - 1U);
}

/* Recursive factorial API */
StackStatus_t Factorial_Recursive(uint32_t number,
                                  uint32_t *result)
{
    if (result == NULL)
        return STACK_NULL_POINTER;

    if (number > FACTORIAL_MAX_INPUT)
        return STACK_INVALID_INPUT;

    *result = Recursive_Helper(number);

    return STACK_SUCCESS;
}

/* Iterative factorial API */
StackStatus_t Factorial_Iterative(uint32_t number,
                                  uint32_t *result)
{
    if (result == NULL)
        return STACK_NULL_POINTER;

    if (number > FACTORIAL_MAX_INPUT)
        return STACK_INVALID_INPUT;

    uint32_t factorial = 1U;

    for (uint32_t i = 2U; i <= number; ++i)
        factorial *= i;

    *result = factorial;

    return STACK_SUCCESS;
}

/* Main function */
int main(void)
{
    const uint32_t number = 5U;

    uint32_t recursive = 0U;
    uint32_t iterative = 0U;

    puts("--- Stack Memory and Function Call Analysis ---\n");

    /* 1. Nested function calls */
    puts("--- Nested Function Calls ---\n");

    Function_A();

    /* 2. Factorial calculation */
    puts("\n--- Factorial Calculation ---\n");

    assert(Factorial_Recursive(number, &recursive)
           == STACK_SUCCESS);

    assert(Factorial_Iterative(number, &iterative)
           == STACK_SUCCESS);

    assert(recursive == 120U && iterative == 120U);

    printf("Input               : %" PRIu32 "\n", number);

    printf("Recursive Factorial : %" PRIu32 "\n", recursive);

    printf("Iterative Factorial : %" PRIu32 "\n", iterative);

    /* 3. Verification */
    puts("\n--- Verification ---\n");

    /* Zero factorial test */
    assert(Factorial_Recursive(0U, &recursive)
           == STACK_SUCCESS);

    assert(Factorial_Iterative(0U, &iterative)
           == STACK_SUCCESS);

    assert(recursive == 1U && iterative == 1U);

    puts("Zero Factorial Test    : PASSED");

    /* Maximum input test */
    assert(Factorial_Recursive(12U, &recursive)
           == STACK_SUCCESS);

    assert(Factorial_Iterative(12U, &iterative)
           == STACK_SUCCESS);

    assert(recursive == 479001600U &&
           iterative == 479001600U);

    puts("Maximum Input Test     : PASSED");

    /* Invalid input test */
    assert(Factorial_Recursive(13U, &recursive)
           == STACK_INVALID_INPUT);

    assert(Factorial_Iterative(13U, &iterative)
           == STACK_INVALID_INPUT);

    assert(Factorial_Recursive(UINT32_MAX, &recursive)
           == STACK_INVALID_INPUT);

    assert(Factorial_Iterative(UINT32_MAX, &iterative)
           == STACK_INVALID_INPUT);

    assert(recursive == 479001600U &&
           iterative == 479001600U);

    puts("Invalid Input Test     : PASSED");

    /* NULL pointer test */
    assert(Factorial_Recursive(5U, NULL)
           == STACK_NULL_POINTER);

    assert(Factorial_Iterative(5U, NULL)
           == STACK_NULL_POINTER);

    puts("NULL Pointer Test      : PASSED");

    /* Compare all valid factorial inputs */
    for (uint32_t i = 0U; i <= FACTORIAL_MAX_INPUT; ++i)
    {
        assert(Factorial_Recursive(i, &recursive)
               == STACK_SUCCESS);

        assert(Factorial_Iterative(i, &iterative)
               == STACK_SUCCESS);

        assert(recursive == iterative);
    }

    puts("Result Comparison Test : PASSED");

    /* Output preservation test */
    assert(Factorial_Recursive(13U, &recursive)
           == STACK_INVALID_INPUT);

    assert(Factorial_Iterative(13U, &iterative)
           == STACK_INVALID_INPUT);

    assert(recursive == 479001600U &&
           iterative == 479001600U);

    puts("Output Preservation    : PASSED");

    puts("\nStack Analysis Status: COMPLETED");

    return 0;
}
