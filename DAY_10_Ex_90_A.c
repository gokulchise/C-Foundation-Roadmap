
#include <stdio.h>
#include <stdint.h>

#define FAN_ON_THRESHOLD     (35)
#define FAN_OFF_THRESHOLD    (30)

#define FAN_ON               (1U)
#define FAN_OFF              (0U)

#define SUCCESS              (1U)
#define FAILURE              (0U)

/* Hysteresis controller structure */
typedef struct
{
    int16_t on_threshold;
    int16_t off_threshold;
    uint8_t state;

} Hysteresis_t;

/* Initialize hysteresis controller */
uint8_t Hysteresis_Init(
    Hysteresis_t *controller,
    int16_t on_threshold,
    int16_t off_threshold)
{
    if ((controller == NULL) ||
        (on_threshold <= off_threshold))
    {
        return FAILURE;
    }

    controller->on_threshold = on_threshold;
    controller->off_threshold = off_threshold;
    controller->state = FAN_OFF;

    return SUCCESS;
}

/* Update hysteresis controller */
uint8_t Hysteresis_Update(
    Hysteresis_t *controller,
    int16_t temperature)
{
    if ((controller == NULL) ||
        (controller->on_threshold <=
         controller->off_threshold))
    {
        return FAILURE;
    }

    /* Turn ON the fan */
    if (temperature >= controller->on_threshold)
    {
        controller->state = FAN_ON;
    }

    /* Turn OFF the fan */
    else if (temperature <= controller->off_threshold)
    {
        controller->state = FAN_OFF;
    }

    /* Otherwise, retain the previous state */

    return SUCCESS;
}

/* Return current fan state */
uint8_t Hysteresis_GetState(
    const Hysteresis_t *controller)
{
    if (controller == NULL)
    {
        return FAN_OFF;
    }

    return controller->state;
}

/* Main function */
int main(void)
{
    Hysteresis_t controller;

    int16_t temperatures[] = {
        25, 30, 33, 35, 37, 34,
        32, 30, 29, 34, 36, 31, 28
    };

    uint16_t on_count = 0U;
    uint16_t off_count = 0U;

    uint8_t previous_state;
    uint8_t current_state;

    uint16_t count = sizeof(temperatures) /
                     sizeof(temperatures[0]);

    /* Initialize controller */
    if (Hysteresis_Init(&controller,
                        FAN_ON_THRESHOLD,
                        FAN_OFF_THRESHOLD) == FAILURE)
    {
        printf("Initialization Failed\n");
        return 1;
    }

    /* Process temperature readings */
    for (uint16_t i = 0U; i < count; i++)
    {
        previous_state = Hysteresis_GetState(&controller);

        if (Hysteresis_Update(&controller,
                              temperatures[i]) == FAILURE)
        {
            printf("Controller Update Failed\n");
            return 1;
        }

        current_state = Hysteresis_GetState(&controller);

        /* Count state transitions */
        if (current_state != previous_state)
        {
            if (current_state == FAN_ON)
            {
                on_count++;
            }
            else
            {
                off_count++;
            }
        }

        printf("Temperature: %d C | Fan: %s\n",
               (int)temperatures[i],
               (current_state == FAN_ON) ? "ON" : "OFF");
    }

    /* Display transition statistics */
    printf("\nTotal ON Transitions  : %u\n",
           (unsigned int)on_count);

    printf("Total OFF Transitions : %u\n",
           (unsigned int)off_count);

    printf("Final Fan State       : %s\n",
           (Hysteresis_GetState(&controller) == FAN_ON)
           ? "ON" : "OFF");

    printf("\nHysteresis Controller Status: COMPLETED\n");

    return 0;
}