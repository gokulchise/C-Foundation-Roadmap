#ifndef CONFIG_VALIDATE_H
#define CONFIG_VALIDATE_H

#include <stdint.h>

/* Preprocessor validation, plus C validation to catch unknown identifiers. */
#define IS_BINARY(x) ((x) == 0 || (x) == 1)
#if !IS_BINARY(FEATURE_UART) || !IS_BINARY(FEATURE_I2C) || \
    !IS_BINARY(FEATURE_ADC) || !IS_BINARY(FEATURE_SENSOR) || \
    !IS_BINARY(FEATURE_LOGGING) || !IS_BINARY(FEATURE_TELEMETRY) || \
    !IS_BINARY(FEATURE_WATCHDOG)
#error "Feature flags must be 0 or 1"
#endif
_Static_assert(IS_BINARY(FEATURE_UART) && IS_BINARY(FEATURE_I2C) &&
               IS_BINARY(FEATURE_ADC) && IS_BINARY(FEATURE_SENSOR) &&
               IS_BINARY(FEATURE_LOGGING) && IS_BINARY(FEATURE_TELEMETRY) &&
               IS_BINARY(FEATURE_WATCHDOG), "Invalid feature flag");
#undef IS_BINARY

#if FEATURE_SENSOR && (!FEATURE_I2C || !FEATURE_ADC)
#error "SENSOR requires I2C and ADC"
#endif
#if FEATURE_LOGGING && !FEATURE_UART
#error "LOGGING requires UART"
#endif
#if FEATURE_TELEMETRY && (!FEATURE_SENSOR || !FEATURE_UART)
#error "TELEMETRY requires SENSOR and UART"
#endif

#if FEATURE_SENSOR
_Static_assert((SENSOR_COUNT) > 0 && (MAX_SENSOR_COUNT) > 0 &&
               (SENSOR_COUNT) <= (MAX_SENSOR_COUNT) &&
               (uintmax_t)(MAX_SENSOR_COUNT) <= UINT32_MAX,
               "Invalid sensor count");
#endif
#if FEATURE_UART
_Static_assert((UART_BAUD_RATE) > 0 &&
               (uintmax_t)(UART_BAUD_RATE) <= UINT32_MAX,
               "Invalid UART baud rate");
#endif
#endif
