/*

Exercise 162: 
	Advanced Variadic Macros
Difficulty: 
	Advanced
Concepts: 
	__VA_ARGS__, variadic functions, va_list, predefined macros, compile-time log filtering and diagnostic logging.

1. Objective
	Develop a configurable embedded diagnostic logging system using variadic macros that support multiple arguments, log severity levels and automatic source-code information.


*/

#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdarg.h>
#include <stdlib.h>

#define LOG_LEVEL_NONE    0
#define LOG_LEVEL_ERROR   1
#define LOG_LEVEL_WARNING 2
#define LOG_LEVEL_INFO    3
#define LOG_LEVEL_DEBUG   4

#ifndef LOG_LEVEL
#define LOG_LEVEL LOG_LEVEL_INFO
#endif

#if LOG_LEVEL < LOG_LEVEL_NONE || LOG_LEVEL > LOG_LEVEL_DEBUG
#error "Invalid LOG_LEVEL: expected 0 to 4"
#endif

/* Also reject an undefined symbolic level or a non-integer value. */
_Static_assert(LOG_LEVEL >= LOG_LEVEL_NONE &&
               LOG_LEVEL <= LOG_LEVEL_DEBUG,
               "Invalid logging configuration");

void Logger_Print(const char *level, const char *file,
                  int line, const char *function,
                  const char *format, ...)
{
    va_list args;
    printf("[%s] [%s:%d] [%s] ", level, file, line, function);
    va_start(args, format);
    vprintf(format, args);
    va_end(args);
    putchar('\n');
}

#define LOG_WRITE(level, ...) do { \
    Logger_Print((level), __FILE__, __LINE__, __func__, \
                 __VA_ARGS__); \
} while (0)

#if LOG_LEVEL >= LOG_LEVEL_ERROR
#define LOG_ERROR(...) LOG_WRITE("ERROR", __VA_ARGS__)
#else
#define LOG_ERROR(...) do { } while (0)
#endif

#if LOG_LEVEL >= LOG_LEVEL_WARNING
#define LOG_WARNING(...) LOG_WRITE("WARNING", __VA_ARGS__)
#else
#define LOG_WARNING(...) do { } while (0)
#endif

#if LOG_LEVEL >= LOG_LEVEL_INFO
#define LOG_INFO(...) LOG_WRITE("INFO", __VA_ARGS__)
#else
#define LOG_INFO(...) do { } while (0)
#endif

#if LOG_LEVEL >= LOG_LEVEL_DEBUG
#define LOG_DEBUG(...) LOG_WRITE("DEBUG", __VA_ARGS__)
#else
#define LOG_DEBUG(...) do { } while (0)
#endif

static const char *const level_names[] = {
    "NONE", "ERROR", "WARNING", "INFO", "DEBUG"
};

static void Logger_Test(void)
{
    int error = 0, warning = 0, info = 0, debug = 0;

    LOG_ERROR("Test error: %d", error++);
    LOG_WARNING("Test warning: %d", warning++);
    LOG_INFO("Test info: %d", info++);
    LOG_DEBUG("Test debug: %d", debug++);

    if (error   != (LOG_LEVEL >= LOG_LEVEL_ERROR) ||
        warning != (LOG_LEVEL >= LOG_LEVEL_WARNING) ||
        info    != (LOG_LEVEL >= LOG_LEVEL_INFO) ||
        debug   != (LOG_LEVEL >= LOG_LEVEL_DEBUG))
    {
        fputs("Argument evaluation test FAILED\n", stderr);
        exit(EXIT_FAILURE);
    }

    puts("All argument evaluation checks: PASSED");
}

int main(void)
{
    uint8_t sensor_id = 2U;
    uint16_t adc_value = 3500U;
    uint32_t timestamp = 1000U;
    int32_t temperature = 850; /* 85.0 C, scaled by 10 */
    int counter = 10;

    /* Suppress unused-variable warnings in filtered builds. */
    (void)sensor_id;
    (void)adc_value;
    (void)timestamp;

    puts("--- Advanced Variadic Macros ---");
    printf("\nActive Log Level: %s\n\n", level_names[LOG_LEVEL]);

    LOG_INFO("System initialized");
    LOG_INFO("Sensor ID: %u", (unsigned)sensor_id);
    LOG_INFO("ADC: %u, Timestamp: %" PRIu32,
             (unsigned)adc_value, timestamp);

    if (temperature > 800)
        LOG_WARNING("Temperature above threshold");

    LOG_ERROR("Sensor %u communication failed", (unsigned)sensor_id);
    LOG_DEBUG("Raw ADC value: %u", (unsigned)adc_value);

    puts("\n--- Log Filtering Test ---");
    for (int i = LOG_LEVEL_ERROR; i <= LOG_LEVEL_DEBUG; ++i)
        printf("%-8s: %s\n", level_names[i],
               i <= LOG_LEVEL ? "ENABLED" : "DISABLED");

    puts("\n--- Argument Evaluation Test ---");
    printf("Counter Before : %d\n", counter);
    LOG_DEBUG("Counter: %d", counter++);
    printf("Counter After  : %d\n", counter);

    if (counter != 10 + (LOG_LEVEL >= LOG_LEVEL_DEBUG))
        return EXIT_FAILURE;

    puts("\n--- Verification ---");
    Logger_Test();
    puts("\nDiagnostic Logging Status: COMPLETED");
    return EXIT_SUCCESS;
}
