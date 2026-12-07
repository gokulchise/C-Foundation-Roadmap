#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#define TASK_ENABLED     (1U)
#define TASK_DISABLED    (0U)

/* Task structure */
typedef struct
{
    void (*handler)(void);

    uint32_t interval;
    uint32_t previous_tick;
    uint8_t enabled;

} Task_t;

/* Task execution counters */
static uint32_t led_count = 0U;
static uint32_t sensor_count = 0U;
static uint32_t uart_count = 0U;

/* LED task */
void LEDTask(void)
{
    led_count++;
    printf("LED Task Executed\n");
}

/* Sensor task */
void SensorTask(void)
{
    sensor_count++;
    printf("Sensor Task Executed\n");
}

/* UART task */
void UARTTask(void)
{
    uart_count++;
    printf("UART Task Executed\n");
}

/* Cooperative task scheduler */
void Scheduler_Run(Task_t *tasks,
                   uint16_t task_count,
                   uint32_t current_tick)
{
    /* Validate task table */
    if (tasks == NULL)
    {
        return;
    }

    for (uint16_t i = 0U; i < task_count; i++)
    {
        /* Skip invalid or disabled tasks */
        if ((tasks[i].enabled == TASK_DISABLED) ||
            (tasks[i].handler == NULL) ||
            (tasks[i].interval == 0U))
        {
            continue;
        }

        /* Check whether task interval has expired */
        if ((uint32_t)(current_tick - tasks[i].previous_tick)
            >= tasks[i].interval)
        {
            /* Update previous execution tick */
            tasks[i].previous_tick = current_tick;

            printf("[%" PRIu32 " ms] ", current_tick);

            /* Execute task through function pointer */
            tasks[i].handler();
        }
    }
}

/* Main function */
int main(void)
{
    /* Initialize task table */
    Task_t tasks[] = {
        {LEDTask,    100U, 0U, TASK_ENABLED},
        {SensorTask, 250U, 0U, TASK_ENABLED},
        {UARTTask,   500U, 0U, TASK_ENABLED}
    };

    uint16_t task_count = sizeof(tasks) /
                          sizeof(tasks[0]);

    /* Simulate system ticks from 0 to 1000 ms */
    for (uint32_t tick = 0U; tick <= 1000U; tick++)
    {
        Scheduler_Run(tasks, task_count, tick);
    }

    printf("\nTotal LED Executions    : %" PRIu32 "\n",
           led_count);

    printf("Total Sensor Executions : %" PRIu32 "\n",
           sensor_count);

    printf("Total UART Executions   : %" PRIu32 "\n",
           uart_count);

    printf("\nScheduler Status: COMPLETED\n");

    return 0;
}

