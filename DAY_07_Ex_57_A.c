
#include <stdio.h>
#include <stdint.h>

/* Demonstrate automatic and static local variables */
void Tick(void)
{
    uint8_t auto_count = 0U;
    static uint8_t static_count = 0U;

    /* Increment both counters */
    auto_count++;
    static_count++;

    /* Display counter values */
    printf("Automatic Counter : %u\n",
           (unsigned int)auto_count);

    printf("Static Counter    : %u\n",
           (unsigned int)static_count);
}

/* Main function */
int main(void)
{
    for (uint8_t i = 1U; i <= 3U; i++)
    {
        printf("Function Call %u:\n", (unsigned int)i);

        Tick();

        printf("\n");
    }

    return 0;
}


/*

- Practical embedded example — Periodic task:

void PeriodicTask(void)
{
    static uint16_t tick_count = 0U;

    tick_count++;

    if (tick_count >= 1000U)
    {
        tick_count = 0U;

        // Execute periodic operation 
    }
}

If PeriodicTask() is called exactly once every 1 ms, the periodic operation executes every 1 second.

Applications: 
    Software timers, switch debouncing, fault counters, state machines and periodic task scheduling.

Remember: 
    Scope determines where a variable is accessible. Storage duration determines how long it exists.

*/
