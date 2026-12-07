#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#define TASK_SENSOR     (1U << 0U)
#define TASK_CONTROL    (1U << 1U)
#define TASK_UART       (1U << 2U)

#define REQUIRED_TASKS  (TASK_SENSOR  | \
                         TASK_CONTROL | \
                         TASK_UART)

#define HEALTH_WINDOW_MS    (100U)

/* Watchdog controller structure */
typedef struct
{
    uint8_t health_mask;
    uint32_t previous_tick;
    uint32_t refresh_count;
    uint32_t failure_count;

} Watchdog_t;

/* Initialize watchdog controller */
void Watchdog_Init(Watchdog_t *watchdog,
                   uint32_t current_tick)
{
    if (watchdog == NULL)
    {
        return;
    }

    watchdog->health_mask = 0U;
    watchdog->previous_tick = current_tick;
    watchdog->refresh_count = 0U;
    watchdog->failure_count = 0U;
}

/* Report successful task execution */
void Watchdog_ReportHealth(Watchdog_t *watchdog,
                           uint8_t task_mask)
{
    if (watchdog == NULL)
    {
        return;
    }

    /* Set only required task bits */
    watchdog->health_mask |=
        (uint8_t)(task_mask & REQUIRED_TASKS);
}

/* Simulate hardware watchdog refresh */
void Watchdog_Refresh(void)
{
    printf("Watchdog Refreshed\n");
}

/* Process watchdog health supervision */
void Watchdog_Process(Watchdog_t *watchdog,
                      uint32_t current_tick)
{
    if (watchdog == NULL)
    {
        return;
    }

    /* Check monitoring window */
    if ((uint32_t)(current_tick -
        watchdog->previous_tick) >= HEALTH_WINDOW_MS)
    {
        printf("[%" PRIu32 " ms] Health Mask: 0x%02X\n",
               current_tick,
               (unsigned int)watchdog->health_mask);

        /* Check whether all required tasks are healthy */
        if ((watchdog->health_mask & REQUIRED_TASKS)
            == REQUIRED_TASKS)
        {
            Watchdog_Refresh();

            watchdog->refresh_count++;
        }
        else
        {
            printf("Watchdog Refresh Withheld\n");

            watchdog->failure_count++;
        }

        /* Prepare for next monitoring window */
        watchdog->health_mask = 0U;
        watchdog->previous_tick = current_tick;

        printf("\n");
    }
}

/* Main function */
int main(void)
{
    Watchdog_t watchdog;

    /* Simulated task health for five windows */
    const uint8_t health_reports[] = {
        TASK_SENSOR | TASK_CONTROL | TASK_UART,
        TASK_SENSOR | TASK_CONTROL,
        TASK_SENSOR | TASK_CONTROL | TASK_UART,
        TASK_CONTROL,
        TASK_SENSOR | TASK_CONTROL | TASK_UART
    };

    uint32_t current_tick = 0U;

    uint16_t count = sizeof(health_reports) /
                     sizeof(health_reports[0]);

    /* Initialize watchdog */
    Watchdog_Init(&watchdog, current_tick);

    /* Simulate five monitoring windows */
    for (uint16_t i = 0U; i < count; i++)
    {
        /* Report successful sensor task */
        if ((health_reports[i] & TASK_SENSOR) != 0U)
        {
            Watchdog_ReportHealth(&watchdog, TASK_SENSOR);
        }

        /* Report successful control task */
        if ((health_reports[i] & TASK_CONTROL) != 0U)
        {
            Watchdog_ReportHealth(&watchdog, TASK_CONTROL);
        }

        /* Report successful UART task */
        if ((health_reports[i] & TASK_UART) != 0U)
        {
            Watchdog_ReportHealth(&watchdog, TASK_UART);
        }

        /* Advance simulated system tick */
        current_tick += HEALTH_WINDOW_MS;

        /* Evaluate task health */
        Watchdog_Process(&watchdog, current_tick);
    }

    /* Display watchdog statistics */
    printf("Total Watchdog Refreshes : %" PRIu32 "\n",
           watchdog.refresh_count);

    printf("Total Health Failures    : %" PRIu32 "\n",
           watchdog.failure_count);

    printf("\nWatchdog Supervision Status: COMPLETED\n");

    return 0;
}
