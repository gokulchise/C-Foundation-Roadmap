#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <assert.h>

/* Increment an 8-bit unsigned counter */
uint8_t Counter_Increment(uint8_t counter)
{
    return (uint8_t)(counter + 1U);
}

/* Calculate elapsed ticks across timer rollover */
uint32_t Timer_GetElapsed(uint32_t previous_tick,
                          uint32_t current_tick)
{
    return (uint32_t)(current_tick - previous_tick);
}

/* Validate consecutive packet sequence numbers */
uint8_t Sequence_IsValid(uint8_t previous,
                         uint8_t current)
{
    uint8_t expected = Counter_Increment(previous);

    return (current == expected) ? 1U : 0U;
}

/* Main function */
int main(void)
{
    uint8_t counter = 254U;

    uint32_t previous_tick = UINT32_MAX - 49U;
    uint32_t current_tick = 50U;

    const uint8_t sequence_numbers[] = {
        253U, 254U, 255U, 0U, 1U, 3U, 4U
    };

    uint32_t valid_count = 0U;
    uint32_t invalid_count = 0U;

    /* 1. Demonstrate counter wraparound */
    printf("--- Unsigned Counter Wraparound ---\n\n");

    for (uint8_t i = 0U; i < 5U; i++)
    {
        printf("Counter: %u\n", (unsigned int)counter);

        counter = Counter_Increment(counter);
    }

    /* 2. Demonstrate timer rollover */
    printf("\n--- Timer Rollover ---\n\n");

    uint32_t elapsed = Timer_GetElapsed(previous_tick,
                                        current_tick);

    printf("Previous Tick : %" PRIu32 "\n", previous_tick);
    printf("Current Tick  : %" PRIu32 "\n", current_tick);
    printf("Elapsed Ticks : %" PRIu32 "\n", elapsed);

    /* 3. Validate packet sequence numbers */
    printf("\n--- Sequence Number Validation ---\n\n");

    for (size_t i = 1U;
         i < sizeof(sequence_numbers) /
             sizeof(sequence_numbers[0]);
         i++)
    {
        uint8_t previous = sequence_numbers[i - 1U];
        uint8_t current = sequence_numbers[i];

        uint8_t valid = Sequence_IsValid(previous,
                                         current);

        if (valid != 0U)
        {
            valid_count++;
        }
        else
        {
            invalid_count++;
        }

        printf("%-3u -> %-3u : %s\n",
               (unsigned int)previous,
               (unsigned int)current,
               valid ? "VALID" : "INVALID");
    }

    printf("\nValid Sequences   : %" PRIu32 "\n",
           valid_count);

    printf("Invalid Sequences : %" PRIu32 "\n",
           invalid_count);

    /* 4. Boundary tests */
    assert(Counter_Increment(254U) == 255U);
    assert(Counter_Increment(255U) == 0U);

    assert(Timer_GetElapsed(100U, 150U) == 50U);
    assert(Timer_GetElapsed(UINT32_MAX, 0U) == 1U);
    assert(Timer_GetElapsed(500U, 500U) == 0U);
    assert(elapsed == 100U);

    assert(Sequence_IsValid(255U, 0U) == 1U);
    assert(Sequence_IsValid(10U, 12U) == 0U);
    assert(Sequence_IsValid(10U, 10U) == 0U);

    assert(valid_count == 5U);
    assert(invalid_count == 1U);

    printf("\nAll Boundary Tests: PASSED\n");

    printf("\nUnsigned Wraparound Status: COMPLETED\n");

    return 0;
}
