#include "modules.h"
#include <stdio.h>
#include <inttypes.h>

#if FEATURE_UART
void UART_Init(void)
{
    printf("UART initialized at %" PRIu32 " baud\n",
           (uint32_t)UART_BAUD_RATE);
}
#endif
#if FEATURE_I2C
void I2C_Init(void)
{
    puts("I2C initialized");
}
#endif
#if FEATURE_ADC
void ADC_Init(void)
{
    puts("ADC initialized");
}
#endif
#if FEATURE_SENSOR
void Sensor_Init(void)
{
    printf("Sensor initialized: %" PRIu32 " channels\n",
           (uint32_t)SENSOR_COUNT);
}
void Sensor_Acquire(void)
{
    puts("Sensor data acquired");
}
#endif
#if FEATURE_LOGGING
void Logger_Init(void)
{
    puts("Logger initialized");
}
void Logger_Run(void)
{
    puts("Diagnostic information logged");
}
#endif
#if FEATURE_TELEMETRY
void Telemetry_Init(void)
{
    puts("Telemetry initialized");
}
void Telemetry_Send(void)
{
    puts("Telemetry packet transmitted");
}
#endif
#if FEATURE_WATCHDOG
void Watchdog_Init(void)
{
    puts("Watchdog initialized");
}
void Watchdog_Refresh(void)
{
    puts("Watchdog refreshed");
}
#endif

/* Keep a valid translation unit even if every feature is disabled. */
_Static_assert(ENABLED_FEATURE_COUNT <= TOTAL_FEATURE_COUNT,
               "Invalid feature count");
