#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <assert.h>

/* Function-like macros */
#define SQUARE(x) ((x) * (x))

#define MAX(a, b) (((a) > (b)) ? (a) : (b))

#define MIN(a, b) (((a) < (b)) ? (a) : (b))

#define CLAMP(x, low, high) \
    MIN(MAX((x), (low)), (high))

/* Private sensor read counter */
static uint32_t read_count = 0U;

/* Simulated sensor read */
uint32_t Sensor_Read(void)
{
    ++read_count;

    return 75U;
}

/* Safe square function */
static inline uint32_t Square_Safe(uint32_t x)
{
    return x * x;
}

/* Safe maximum function */
static inline uint32_t Max_Safe(uint32_t a, uint32_t b)
{
    return (a > b) ? a : b;
}

/* Safe minimum function */
static inline uint32_t Min_Safe(uint32_t a, uint32_t b)
{
    return (a < b) ? a : b;
}

/* Safe clamp function */
static inline uint32_t Clamp_Safe(uint32_t value,
                                  uint32_t low,
                                  uint32_t high)
{
    return Min_Safe(Max_Safe(value, low), high);
}

/* Demonstrate macro side effects */
void Macro_DemonstrateSideEffects(void)
{
    uint32_t value = 5U;
    uint32_t result;

    puts("--- Macro Side Effect Demonstration ---\n");

    /* 1. Macro evaluation */
    printf("Initial Value       : %" PRIu32 "\n", value);

    result = MAX(value++, 3U);

    printf("Macro MAX Result    : %" PRIu32 "\n", result);

    printf("Value After Macro   : %" PRIu32 "\n", value);

    assert(result == 6U && value == 7U);

    /* 2. Safe inline function evaluation */
    value = 5U;

    printf("\nInitial Value       : %" PRIu32 "\n", value);

    result = Max_Safe(value++, 3U);

    printf("Safe MAX Result     : %" PRIu32 "\n", result);

    printf("Value After Function: %" PRIu32 "\n", value);

    assert(result == 5U && value == 6U);

    /* 3. Sensor read comparison */
    puts("\n--- Sensor Read Comparison ---\n");

    read_count = 0U;

    result = MAX(Sensor_Read(), 50U);

    printf("Macro MAX Result    : %" PRIu32 "\n", result);

    printf("Sensor Read Count   : %" PRIu32 "\n", read_count);

    assert(result == 75U && read_count == 2U);

    /* Safe sensor read */
    read_count = 0U;

    result = Max_Safe(Sensor_Read(), 50U);

    printf("\nSafe MAX Result     : %" PRIu32 "\n", result);

    printf("Sensor Read Count   : %" PRIu32 "\n", read_count);

    assert(result == 75U && read_count == 1U);
}

/* Verify safe inline functions */
void Macro_TestSafeFunctions(void)
{
    uint32_t value = 5U;

    uint32_t square = Square_Safe(value++);

    uint32_t minimum = Min_Safe(10U, 5U);

    uint32_t maximum = Max_Safe(10U, 5U);

    uint32_t clamped = Clamp_Safe(150U, 10U, 100U);

    puts("\n--- Safe Inline Functions ---\n");

    printf("Square Result       : %" PRIu32 "\n", square);

    printf("Minimum Result      : %" PRIu32 "\n", minimum);

    printf("Maximum Result      : %" PRIu32 "\n", maximum);

    printf("Clamp Result        : %" PRIu32 "\n", clamped);

    /* Verify results and side effects */
    assert(square == 25U && value == 6U);

    assert(minimum == 5U);
    assert(maximum == 10U);
    assert(clamped == 100U);

    /* Boundary tests */
    assert(Square_Safe(0U) == 0U);

    assert(Min_Safe(5U, 5U) == 5U);
    assert(Max_Safe(5U, 5U) == 5U);

    assert(Clamp_Safe(5U, 10U, 100U) == 10U);
    assert(Clamp_Safe(10U, 10U, 100U) == 10U);
    assert(Clamp_Safe(50U, 10U, 100U) == 50U);
    assert(Clamp_Safe(100U, 10U, 100U) == 100U);
    assert(Clamp_Safe(50U, 20U, 20U) == 20U);

    /* Compare side-effect-free macro results */
    assert(SQUARE(5U) == Square_Safe(5U));

    assert(MIN(10U, 5U) == minimum);

    assert(MAX(10U, 5U) == maximum);

    assert(CLAMP(150U, 10U, 100U) == clamped);

    /* Verify single sensor evaluation */
    read_count = 0U;

    uint32_t result =
        Clamp_Safe(Sensor_Read(), 10U, 100U);

    assert(result == 75U && read_count == 1U);
}

/* Main function */
int main(void)
{
    puts("--- Repeated Evaluation and Side Effects ---\n");

    Macro_DemonstrateSideEffects();

    Macro_TestSafeFunctions();

    puts("\n--- Verification ---\n");

    puts("Repeated Evaluation Test : PASSED");
    puts("Single Evaluation Test   : PASSED");
    puts("Sensor Read Count Test   : PASSED");
    puts("Safe Square Test         : PASSED");
    puts("Safe Minimum Test        : PASSED");
    puts("Safe Maximum Test        : PASSED");
    puts("Safe Clamp Test          : PASSED");

    puts("\nSide Effect Analysis Status: COMPLETED");

    return 0;
}