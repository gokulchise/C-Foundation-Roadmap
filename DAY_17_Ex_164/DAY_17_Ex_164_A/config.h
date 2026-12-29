#ifndef CONFIG_H
#define CONFIG_H

/* Defaults can be overridden with compiler -D options. */
#ifndef FEATURE_UART
#define FEATURE_UART 1
#endif
#ifndef FEATURE_I2C
#define FEATURE_I2C 1
#endif
#ifndef FEATURE_ADC
#define FEATURE_ADC 1
#endif
#ifndef FEATURE_SENSOR
#define FEATURE_SENSOR 1
#endif
#ifndef FEATURE_LOGGING
#define FEATURE_LOGGING 1
#endif
#ifndef FEATURE_TELEMETRY
#define FEATURE_TELEMETRY 0
#endif
#ifndef FEATURE_WATCHDOG
#define FEATURE_WATCHDOG 1
#endif
#ifndef SENSOR_COUNT
#define SENSOR_COUNT 4U
#endif
#ifndef MAX_SENSOR_COUNT
#define MAX_SENSOR_COUNT 8U
#endif
#ifndef UART_BAUD_RATE
#define UART_BAUD_RATE 115200U
#endif

#define TOTAL_FEATURE_COUNT 7U
#define ENABLED_FEATURE_COUNT ((FEATURE_UART) + (FEATURE_I2C) + \
    (FEATURE_ADC) + (FEATURE_SENSOR) + (FEATURE_LOGGING) + \
    (FEATURE_TELEMETRY) + (FEATURE_WATCHDOG))
#define DISABLED_FEATURE_COUNT (TOTAL_FEATURE_COUNT - ENABLED_FEATURE_COUNT)

#include "config_validate.h"
#endif
