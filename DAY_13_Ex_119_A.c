
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <inttypes.h>
#include <assert.h>

/* Increment without unsigned wraparound */
static uint32_t IncrementSaturated(uint32_t count)
{
    if (count < UINT32_MAX)
        ++count;

    return count;
}

/* Automatic local counter */
uint32_t Counter_Automatic(void)
{
    uint32_t count = 0U;

    return ++count;
}

/* Static local counter */
uint32_t Counter_Static(void)
{
    static uint32_t count = 0U;

    count = IncrementSaturated(count);

    return count;
}

/* Persistent event counter with reset */
uint32_t Counter_Event(bool reset)
{
    static uint32_t count = 0U;

    if (reset)
        count = 0U;
    else
        count = IncrementSaturated(count);

    return count;
}

/* Main function */
int main(void)
{
    const uint32_t number_of_calls = 5U;

    puts("--- Automatic and Static Storage Duration ---\n");

    puts("Call    Automatic Counter    Static Counter");

    /* 1. Automatic and static counter demonstration */
    for (uint32_t i = 1U; i <= number_of_calls; ++i)
    {
        uint32_t automatic = Counter_Automatic();
        uint32_t persistent = Counter_Static();

        assert(automatic == 1U);
        assert(persistent == i);

        printf("%-8" PRIu32 "%-21" PRIu32 "%" PRIu32 "\n",
               i, automatic, persistent);
    }

    /* 2. Persistent event counter */
    puts("\n--- Persistent Event Counter ---\n");

    for (uint32_t i = 1U; i <= 3U; ++i)
    {
        uint32_t count = Counter_Event(false);

        assert(count == i);

        printf("Event %" PRIu32 "      : %" PRIu32 "\n",
               i, count);
    }

    /* 3. Reset event counter */
    uint32_t count = Counter_Event(true);

    assert(count == 0U);

    printf("Reset        : %" PRIu32 "\n", count);

    /* Repeated reset test */
    count = Counter_Event(true);

    assert(count == 0U);

    /* 4. Events after reset */
    for (uint32_t i = 4U; i <= 5U; ++i)
    {
        count = Counter_Event(false);

        assert(count == i - 3U);

        printf("Event %" PRIu32 "      : %" PRIu32 "\n",
               i, count);
    }

    /* 5. Verification */
    puts("\n--- Verification ---\n");

    puts("Automatic Counter Test : PASSED");
    puts("Static Counter Test    : PASSED");
    puts("Event Counter Test     : PASSED");
    puts("Counter Reset Test     : PASSED");

    /* 6. Saturation boundary tests */
    assert(IncrementSaturated(UINT32_MAX - 1U)
           == UINT32_MAX);

    assert(IncrementSaturated(UINT32_MAX)
           == UINT32_MAX);

    puts("Saturation Test        : PASSED");

    puts("\nStorage Duration Status: COMPLETED");

    return 0;
}
