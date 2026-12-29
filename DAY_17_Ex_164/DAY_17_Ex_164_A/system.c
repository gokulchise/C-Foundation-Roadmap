#include "system.h"
#include "modules.h"
#include <stdio.h>

/* String selection depends only on compile-time constants. */
#define PRINT_FEATURE(name, flag) \
    printf("%-11s: %s\n", (name), (flag) ? "ENABLED" : "DISABLED")

void System_PrintConfig(void)
{
    puts("--- Feature Configuration ---");
    PRINT_FEATURE("UART", FEATURE_UART);
    PRINT_FEATURE("I2C", FEATURE_I2C);
    PRINT_FEATURE("ADC", FEATURE_ADC);
    PRINT_FEATURE("SENSOR", FEATURE_SENSOR);
    PRINT_FEATURE("LOGGING", FEATURE_LOGGING);
    PRINT_FEATURE("TELEMETRY", FEATURE_TELEMETRY);
    PRINT_FEATURE("WATCHDOG", FEATURE_WATCHDOG);
    printf("\nTotal Features   : %u\n", (unsigned)TOTAL_FEATURE_COUNT);
    printf("Enabled Features : %u\n", (unsigned)ENABLED_FEATURE_COUNT);
    printf("Disabled Features: %u\n", (unsigned)DISABLED_FEATURE_COUNT);
}
#undef PRINT_FEATURE

void System_Init(void)
{
    puts("\n--- System Initialization ---");
#if FEATURE_UART
    UART_Init();
#endif
#if FEATURE_I2C
    I2C_Init();
#endif
#if FEATURE_ADC
    ADC_Init();
#endif
#if FEATURE_SENSOR
    Sensor_Init();
#endif
#if FEATURE_LOGGING
    Logger_Init();
#endif
#if FEATURE_TELEMETRY
    Telemetry_Init();
#endif
#if FEATURE_WATCHDOG
    Watchdog_Init();
#endif
#if ENABLED_FEATURE_COUNT == 0
    puts("No modules enabled");
#endif
}

void System_Run(void)
{
    puts("\n--- System Execution ---");
#if FEATURE_SENSOR
    Sensor_Acquire();
#endif
#if FEATURE_LOGGING
    Logger_Run();
#endif
#if FEATURE_TELEMETRY
    Telemetry_Send();
#endif
#if FEATURE_WATCHDOG
    Watchdog_Refresh();
#endif
#if !(FEATURE_SENSOR || FEATURE_LOGGING || FEATURE_TELEMETRY || FEATURE_WATCHDOG)
    puts("No periodic operations enabled");
#endif
}
