
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

/* Task intervals in milliseconds */
#define LED_INTERVAL       (100U)
#define SENSOR_INTERVAL    (250U)
#define UART_INTERVAL      (500U)

/* Previous execution ticks */
static uint32_t led_previous_tick = 0U;
static uint32_t sensor_previous_tick = 0U;
static uint32_t uart_previous_tick = 0U;

/* Task execution counters */
static uint32_t led_count = 0U;
static uint32_t sensor_count = 0U;
static uint32_t uart_count = 0U;

/* LED task */
void LEDTask(void)
{
    led_count++;
    printf("LED Toggled\n");
}

/* Sensor task */
void SensorTask(void)
{
    sensor_count++;
    printf("Sensor Read\n");
}

/* UART task */
void UARTTask(void)
{
    uart_count++;
    printf("UART Transmitted\n");
}

/* Nonblocking task scheduler */
void SchedulerRun(uint32_t current_tick)
{
    /* Check LED task */
    if ((uint32_t)(current_tick - led_previous_tick)
        >= LED_INTERVAL)
    {
        led_previous_tick = current_tick;

        printf("[%" PRIu32 " ms] ", current_tick);
        LEDTask();
    }

    /* Check Sensor task */
    if ((uint32_t)(current_tick - sensor_previous_tick)
        >= SENSOR_INTERVAL)
    {
        sensor_previous_tick = current_tick;

        printf("[%" PRIu32 " ms] ", current_tick);
        SensorTask();
    }

    /* Check UART task */
    if ((uint32_t)(current_tick - uart_previous_tick)
        >= UART_INTERVAL)
    {
        uart_previous_tick = current_tick;

        printf("[%" PRIu32 " ms] ", current_tick);
        UARTTask();
    }
}

/* Main function */
int main(void)
{
    /* Simulate system tick from 0 to 1000 ms */
    for (uint32_t tick = 0U; tick <= 1000U; tick++)
    {
        SchedulerRun(tick);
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
