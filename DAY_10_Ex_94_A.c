#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#define LOG_CAPACITY    (5U)
#define LOG_SUCCESS     (1U)
#define LOG_FAILURE     (0U)

/* Diagnostic event types */
typedef enum
{
    EVENT_SYSTEM_START,
    EVENT_SENSOR_ERROR,
    EVENT_MOTOR_FAULT,
    EVENT_UART_TIMEOUT,
    EVENT_FAULT_RESET,
    EVENT_WATCHDOG_REFRESH,
    EVENT_SYSTEM_STOP

} EventType_t;

/* Individual log entry */
typedef struct
{
    uint32_t timestamp;
    EventType_t event;

} LogEntry_t;

/* Circular event log */
typedef struct
{
    LogEntry_t entries[LOG_CAPACITY];

    uint8_t write_index;
    uint8_t count;
    uint32_t overwrite_count;

} EventLog_t;

/* Initialize event log */
void Log_Init(EventLog_t *log)
{
    if (log == NULL)
    {
        return;
    }

    log->write_index = 0U;
    log->count = 0U;
    log->overwrite_count = 0U;
}

/* Return diagnostic event name */
const char *Log_GetEventName(EventType_t event)
{
    switch (event)
    {
        case EVENT_SYSTEM_START:
            return "SYSTEM_START";

        case EVENT_SENSOR_ERROR:
            return "SENSOR_ERROR";

        case EVENT_MOTOR_FAULT:
            return "MOTOR_FAULT";

        case EVENT_UART_TIMEOUT:
            return "UART_TIMEOUT";

        case EVENT_FAULT_RESET:
            return "FAULT_RESET";

        case EVENT_WATCHDOG_REFRESH:
            return "WATCHDOG_REFRESH";

        case EVENT_SYSTEM_STOP:
            return "SYSTEM_STOP";

        default:
            return "UNKNOWN_EVENT";
    }
}

/* Add a new diagnostic event */
uint8_t Log_Add(EventLog_t *log,
                uint32_t timestamp,
                EventType_t event)
{
    /* Validate parameters */
    if ((log == NULL) ||
        (event < EVENT_SYSTEM_START) ||
        (event > EVENT_SYSTEM_STOP))
    {
        return LOG_FAILURE;
    }

    /* Store event at current write index */
    log->entries[log->write_index].timestamp = timestamp;
    log->entries[log->write_index].event = event;

    /* Move write index circularly */
    log->write_index = (uint8_t)(
        (log->write_index + 1U) % LOG_CAPACITY);

    /* Update stored event count */
    if (log->count < LOG_CAPACITY)
    {
        log->count++;
    }
    else
    {
        /* Oldest event overwritten */
        log->overwrite_count++;
    }

    return LOG_SUCCESS;
}

/* Display events from oldest to newest */
void Log_Print(const EventLog_t *log)
{
    uint8_t oldest_index;
    uint8_t index;

    if (log == NULL)
    {
        return;
    }

    /* Calculate oldest event index */
    oldest_index = (uint8_t)(
        (log->write_index + LOG_CAPACITY -
         log->count) % LOG_CAPACITY);

    /* Display events in insertion order */
    for (uint8_t i = 0U; i < log->count; i++)
    {
        index = (uint8_t)(
            (oldest_index + i) % LOG_CAPACITY);

        printf("[%" PRIu32 " ms] %s\n",
               log->entries[index].timestamp,
               Log_GetEventName(log->entries[index].event));
    }
}

/* Clear diagnostic event log */
void Log_Clear(EventLog_t *log)
{
    Log_Init(log);
}

/* Main function */
int main(void)
{
    EventLog_t event_log;

    /* Initialize diagnostic log */
    Log_Init(&event_log);

    /* Simulate diagnostic events */
    Log_Add(&event_log, 0U,   EVENT_SYSTEM_START);
    Log_Add(&event_log, 100U, EVENT_SENSOR_ERROR);
    Log_Add(&event_log, 200U, EVENT_MOTOR_FAULT);
    Log_Add(&event_log, 300U, EVENT_UART_TIMEOUT);
    Log_Add(&event_log, 400U, EVENT_FAULT_RESET);
    Log_Add(&event_log, 500U, EVENT_WATCHDOG_REFRESH);
    Log_Add(&event_log, 600U, EVENT_SYSTEM_STOP);

    /* Display diagnostic history */
    printf("Diagnostic Event Log:\n");

    Log_Print(&event_log);

    /* Display log statistics */
    printf("\nTotal Events Stored : %u\n",
           (unsigned int)event_log.count);

    printf("Overwritten Events  : %" PRIu32 "\n",
           event_log.overwrite_count);

    /* Clear diagnostic log */
    Log_Clear(&event_log);

    printf("\nEvent Log Cleared\n");

    printf("Total Events Stored : %u\n",
           (unsigned int)event_log.count);

    printf("\nDiagnostic Event Log Status: COMPLETED\n");

    return 0;
}


