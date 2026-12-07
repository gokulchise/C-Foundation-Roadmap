
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#define DEBOUNCE_TIME_MS    (20U)

#define BUTTON_RELEASED     (0U)
#define BUTTON_PRESSED      (1U)

/* Nonblocking button debouncing */
uint8_t ButtonDebounce(uint8_t raw_state,
                       uint32_t current_tick)
{
    static uint8_t previous_raw_state = BUTTON_RELEASED;
    static uint8_t stable_state = BUTTON_RELEASED;
    static uint32_t last_change_tick = 0U;

    /* Detect raw state change */
    if (raw_state != previous_raw_state)
    {
        previous_raw_state = raw_state;
        last_change_tick = current_tick;
    }

    /* Check whether the input remains stable */
    if ((uint32_t)(current_tick - last_change_tick)
        >= DEBOUNCE_TIME_MS)
    {
        stable_state = raw_state;
    }

    return stable_state;
}

/* Main function */
int main(void)
{
    uint32_t tick_data[] = {
        0U, 5U, 10U, 15U, 20U, 25U,
        35U, 45U, 100U, 105U, 110U, 130U
    };

    uint8_t button_data[] = {
        0U, 1U, 0U, 1U, 0U, 1U,
        1U, 1U, 0U, 1U, 0U, 0U
    };

    uint16_t length = sizeof(button_data) /
                      sizeof(button_data[0]);

    uint8_t previous_state = BUTTON_RELEASED;
    uint8_t current_state;

    uint16_t press_count = 0U;
    uint16_t release_count = 0U;

    for (uint16_t i = 0U; i < length; i++)
    {
        current_state = ButtonDebounce(
            button_data[i],
            tick_data[i]);

        /* Detect valid button state transition */
        if (current_state != previous_state)
        {
            if (current_state == BUTTON_PRESSED)
            {
                press_count++;

                printf("[%" PRIu32 " ms] Button PRESSED\n",
                       tick_data[i]);
            }
            else
            {
                release_count++;

                printf("[%" PRIu32 " ms] Button RELEASED\n",
                       tick_data[i]);
            }

            previous_state = current_state;
        }
    }

    printf("\nTotal Valid Presses  : %u\n",
           (unsigned int)press_count);

    printf("Total Valid Releases : %u\n",
           (unsigned int)release_count);

    printf("\nDebouncing Status: COMPLETED\n");

    return 0;
}
