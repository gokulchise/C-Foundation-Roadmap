
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

/* System configuration */
#define FAN_ON_THRESHOLD    (35)
#define FAN_OFF_THRESHOLD   (30)

#define SAMPLE_INTERVAL_MS  (100U)
#define HEALTH_WINDOW_MS    (100U)
#define LOG_CAPACITY        (10U)

#define FAN_PIN             (3U)
#define FAN_ON              (1U)
#define FAN_OFF             (0U)

/* Task health bitmasks */
#define TASK_SENSOR         (1U << 0U)
#define TASK_CONTROL        (1U << 1U)
#define TASK_DIAGNOSTIC     (1U << 2U)

#define REQUIRED_TASKS      (TASK_SENSOR  | \
                             TASK_CONTROL | \
                             TASK_DIAGNOSTIC)

/* Sensor status */
typedef enum
{
    SENSOR_SUCCESS,
    SENSOR_COMM_ERROR,
    SENSOR_INVALID_PARAM

} SensorStatus_t;

/* Mock sensor structure */
typedef struct
{
    int16_t temperature;
    SensorStatus_t status;
    uint8_t reset_request;

} MockSensor_t;

/* Sensor driver interface */
typedef struct
{
    void *context;
    SensorStatus_t (*read)(void *, int16_t *);

} SensorDriver_t;

/* GPIO driver interface */
typedef struct
{
    void *context;
    void (*write)(void *, uint8_t, uint8_t);

} GPIO_Driver_t;

/* Scheduler task structure */
typedef struct
{
    void (*handler)(void);
    uint32_t interval;
    uint32_t previous_tick;
    uint8_t enabled;

} Task_t;

/* Diagnostic event types */
typedef enum
{
    EVENT_SYSTEM_START,
    EVENT_FAN_ON,
    EVENT_FAN_OFF,
    EVENT_SENSOR_ERROR,
    EVENT_FAULT_LATCHED,
    EVENT_FAULT_RESET,
    EVENT_WATCHDOG_FAILURE,
    EVENT_COUNT

} EventType_t;

/* Diagnostic log entry */
typedef struct
{
    uint32_t timestamp;
    EventType_t event;

} LogEntry_t;

/* Application state and statistics */
typedef struct
{
    int16_t temperature;

    uint8_t fan_state;
    uint8_t fault_active;
    uint8_t fault_latched;

    uint32_t sensor_ok;
    uint32_t sensor_failed;

    uint32_t fan_on_count;
    uint32_t fan_off_count;

    uint32_t fault_count;
    uint32_t reset_count;

    uint32_t watchdog_ok;
    uint32_t watchdog_failed;

} System_t;

/* Global system variables */
static System_t system_state;
static MockSensor_t mock_sensor;

static uint8_t gpio_register;
static uint32_t current_tick;

static uint8_t health_mask;
static uint32_t watchdog_tick;

static LogEntry_t event_log[LOG_CAPACITY];
static uint8_t log_write;
static uint8_t log_count;


/*=============================================
  MODULE 1: SENSOR DRIVER
=============================================*/

static SensorStatus_t Sensor_MockRead(
    void *context,
    int16_t *temperature)
{
    if (context == NULL || temperature == NULL)
        return SENSOR_INVALID_PARAM;

    const MockSensor_t *sensor = context;

    if (sensor->status == SENSOR_SUCCESS)
        *temperature = sensor->temperature;

    return sensor->status;
}

SensorStatus_t Sensor_Read(
    const SensorDriver_t *driver,
    int16_t *temperature)
{
    if (driver == NULL ||
        driver->context == NULL ||
        driver->read == NULL ||
        temperature == NULL)
    {
        return SENSOR_INVALID_PARAM;
    }

    int16_t temporary = 0;

    SensorStatus_t status =
        driver->read(driver->context, &temporary);

    /* Preserve previous temperature on failure */
    if (status == SENSOR_SUCCESS)
        *temperature = temporary;

    return status;
}


/*=============================================
  MODULE 2: GPIO DRIVER
=============================================*/

static void GPIO_MockWrite(
    void *context,
    uint8_t pin,
    uint8_t value)
{
    uint8_t *reg = context;

    uint8_t mask = (uint8_t)(1U << pin);

    if (value == FAN_ON)
        *reg |= mask;
    else
        *reg &= (uint8_t)~mask;
}

uint8_t GPIO_WritePin(
    const GPIO_Driver_t *driver,
    uint8_t pin,
    uint8_t value)
{
    if (driver == NULL ||
        driver->context == NULL ||
        driver->write == NULL ||
        pin >= 8U ||
        value > 1U)
    {
        return 0U;
    }

    driver->write(driver->context, pin, value);

    return 1U;
}

/* Initialize driver interfaces */
static const SensorDriver_t sensor_driver = {
    &mock_sensor,
    Sensor_MockRead
};

static const GPIO_Driver_t gpio_driver = {
    &gpio_register,
    GPIO_MockWrite
};


/*=============================================
  MODULE 3: DIAGNOSTIC EVENT LOG
=============================================*/

void Log_Add(uint32_t timestamp,
             EventType_t event)
{
    if ((unsigned int)event >= EVENT_COUNT)
        return;

    event_log[log_write] =
        (LogEntry_t){timestamp, event};

    log_write = (uint8_t)(
        (log_write + 1U) % LOG_CAPACITY);

    if (log_count < LOG_CAPACITY)
        log_count++;
}

void Log_Print(void)
{
    static const char *const names[] = {
        "SYSTEM_START",
        "FAN_ON",
        "FAN_OFF",
        "SENSOR_ERROR",
        "FAULT_LATCHED",
        "FAULT_RESET",
        "WATCHDOG_FAILURE"
    };

    uint8_t oldest = (uint8_t)(
        (log_write + LOG_CAPACITY -
         log_count) % LOG_CAPACITY);

    printf("\nDiagnostic Event Log:\n");

    for (uint8_t i = 0U; i < log_count; i++)
    {
        uint8_t index = (uint8_t)(
            (oldest + i) % LOG_CAPACITY);

        printf("[%" PRIu32 " ms] %s\n",
               event_log[index].timestamp,
               names[event_log[index].event]);
    }
}


/*=============================================
  MODULE 4: WATCHDOG SUPERVISION
=============================================*/

void Watchdog_ReportHealth(uint8_t task_mask)
{
    health_mask |=
        (uint8_t)(task_mask & REQUIRED_TASKS);
}

void Watchdog_Process(uint32_t tick)
{
    if ((uint32_t)(tick - watchdog_tick)
        < HEALTH_WINDOW_MS)
    {
        return;
    }

    if ((health_mask & REQUIRED_TASKS)
        == REQUIRED_TASKS)
    {
        /* Simulate hardware watchdog refresh */
        system_state.watchdog_ok++;
    }
    else
    {
        system_state.watchdog_failed++;

        Log_Add(tick, EVENT_WATCHDOG_FAILURE);

        printf("[%" PRIu32
               " ms] Watchdog Refresh Withheld\n",
               tick);
    }

    health_mask = 0U;
    watchdog_tick = tick;
}


/*=============================================
  MODULE 5: SYSTEM INITIALIZATION
=============================================*/

void System_Init(void)
{
    system_state = (System_t){0};
    mock_sensor = (MockSensor_t){0};

    current_tick = 0U;
    watchdog_tick = 0U;

    health_mask = 0U;
    gpio_register = 0U;

    log_write = 0U;
    log_count = 0U;

    Log_Add(current_tick, EVENT_SYSTEM_START);
}


/*=============================================
  MODULE 6: FAULT RECOVERY
=============================================*/

void System_ResetFault(void)
{
    if (system_state.fault_active != 0U)
    {
        printf("[%" PRIu32
               " ms] Fault Reset Rejected\n",
               current_tick);
    }
    else if (system_state.fault_latched != 0U)
    {
        system_state.fault_latched = 0U;
        system_state.reset_count++;

        Log_Add(current_tick, EVENT_FAULT_RESET);

        printf("[%" PRIu32
               " ms] Fault Reset Successful\n",
               current_tick);
    }
}


/*=============================================
  MODULE 7: SENSOR TASK
=============================================*/

void SensorTask(void)
{
    if (Sensor_Read(&sensor_driver,
                    &system_state.temperature)
        == SENSOR_SUCCESS)
    {
        system_state.sensor_ok++;
        system_state.fault_active = 0U;

        Watchdog_ReportHealth(TASK_SENSOR);
    }
    else
    {
        system_state.sensor_failed++;
        system_state.fault_active = 1U;

        Log_Add(current_tick, EVENT_SENSOR_ERROR);

        /* Latch a newly detected fault */
        if (system_state.fault_latched == 0U)
        {
            system_state.fault_latched = 1U;
            system_state.fault_count++;

            Log_Add(current_tick,
                    EVENT_FAULT_LATCHED);
        }
    }
}


/*=============================================
  MODULE 8: CONTROL TASK
=============================================*/

void ControlTask(void)
{
    uint8_t next_state = system_state.fan_state;

    /* Process explicit reset request */
    if (mock_sensor.reset_request != 0U)
        System_ResetFault();

    /* Fault override and hysteresis control */
    if (system_state.fault_latched != 0U ||
        system_state.temperature >= FAN_ON_THRESHOLD)
    {
        next_state = FAN_ON;
    }
    else if (system_state.temperature
             <= FAN_OFF_THRESHOLD)
    {
        next_state = FAN_OFF;
    }

    /* Update GPIO actuator */
    if (GPIO_WritePin(&gpio_driver,
                      FAN_PIN,
                      next_state) == 0U)
    {
        return;
    }

    /* Count and log fan transitions */
    if (next_state != system_state.fan_state)
    {
        system_state.fan_state = next_state;

        if (next_state == FAN_ON)
        {
            system_state.fan_on_count++;

            Log_Add(current_tick, EVENT_FAN_ON);
        }
        else
        {
            system_state.fan_off_count++;

            Log_Add(current_tick, EVENT_FAN_OFF);
        }
    }

    Watchdog_ReportHealth(TASK_CONTROL);
}


/*=============================================
  MODULE 9: DIAGNOSTIC TASK
=============================================*/

void DiagnosticTask(void)
{
    const char *fan =
        system_state.fan_state == FAN_ON
        ? "ON" : "OFF";

    if (system_state.fault_active != 0U)
    {
        printf("[%" PRIu32
               " ms] Sensor Error | Fan: %s | Latch: %u\n",
               current_tick,
               fan,
               (unsigned int)system_state.fault_latched);
    }
    else
    {
        printf("[%" PRIu32
               " ms] Temp: %d C | Fan: %-3s | Latch: %u\n",
               current_tick,
               (int)system_state.temperature,
               fan,
               (unsigned int)system_state.fault_latched);
    }

    Watchdog_ReportHealth(TASK_DIAGNOSTIC);
}


/*=============================================
  MODULE 10: COOPERATIVE TASK SCHEDULER
=============================================*/

void Scheduler_Run(Task_t *tasks,
                   uint16_t task_count,
                   uint32_t tick)
{
    if (tasks == NULL)
        return;

    for (uint16_t i = 0U; i < task_count; i++)
    {
        Task_t *task = &tasks[i];

        if (task->enabled == 0U ||
            task->handler == NULL ||
            task->interval == 0U)
        {
            continue;
        }

        if ((uint32_t)(tick - task->previous_tick)
            >= task->interval)
        {
            task->previous_tick = tick;

            task->handler();
        }
    }
}


/*=============================================
  MODULE 11: MAIN APPLICATION
=============================================*/

int main(void)
{
    /* Simulated sensor readings */
    const MockSensor_t samples[] = {
        {25, SENSOR_SUCCESS,    0U},
        {32, SENSOR_SUCCESS,    0U},
        {36, SENSOR_SUCCESS,    0U},
        {38, SENSOR_SUCCESS,    0U},
        {33, SENSOR_SUCCESS,    0U},
        { 0, SENSOR_COMM_ERROR, 0U},
        {37, SENSOR_SUCCESS,    0U},
        {37, SENSOR_SUCCESS,    1U},
        {34, SENSOR_SUCCESS,    0U},
        {29, SENSOR_SUCCESS,    0U}
    };

    /* Scheduler task table */
    Task_t tasks[] = {
        {SensorTask,     SAMPLE_INTERVAL_MS, 0U, 1U},
        {ControlTask,    SAMPLE_INTERVAL_MS, 0U, 1U},
        {DiagnosticTask, SAMPLE_INTERVAL_MS, 0U, 1U}
    };

    System_Init();

    /* Simulate ten monitoring windows */
    for (uint16_t i = 0U;
         i < sizeof(samples) / sizeof(samples[0]);
         i++)
    {
        mock_sensor = samples[i];

        current_tick += SAMPLE_INTERVAL_MS;

        Scheduler_Run(
            tasks,
            (uint16_t)(sizeof(tasks) / sizeof(tasks[0])),
            current_tick);

        Watchdog_Process(current_tick);
    }

    /* Display diagnostic event history */
    Log_Print();

    /* Display system summary */
    printf("\nSystem Summary:\n");

    printf("Successful Sensor Reads : %" PRIu32 "\n",
           system_state.sensor_ok);

    printf("Failed Sensor Reads     : %" PRIu32 "\n",
           system_state.sensor_failed);

    printf("Fan ON Transitions      : %" PRIu32 "\n",
           system_state.fan_on_count);

    printf("Fan OFF Transitions     : %" PRIu32 "\n",
           system_state.fan_off_count);

    printf("Fault Events            : %" PRIu32 "\n",
           system_state.fault_count);

    printf("Successful Fault Resets : %" PRIu32 "\n",
           system_state.reset_count);

    printf("Watchdog Refreshes      : %" PRIu32 "\n",
           system_state.watchdog_ok);

    printf("Watchdog Failures       : %" PRIu32 "\n",
           system_state.watchdog_failed);

    printf("Final GPIO Register     : 0x%02X\n",
           (unsigned int)gpio_register);

    printf("Final Fan State         : %s\n",
           system_state.fan_state == FAN_ON
           ? "ON" : "OFF");

    printf("Final Fault Latch       : %u\n",
           (unsigned int)system_state.fault_latched);

    printf("\nFirmware Simulation Status: COMPLETED\n");

    return 0;
}



