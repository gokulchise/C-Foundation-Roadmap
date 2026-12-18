#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <assert.h>

/* Diagnostic configuration */
#ifndef DEBUG_ENABLE
#define DEBUG_ENABLE 1
#endif

#define LOG_LEVEL_ERROR   1U
#define LOG_LEVEL_WARNING 2U
#define LOG_LEVEL_INFO    3U

#ifndef LOG_LEVEL
#define LOG_LEVEL LOG_LEVEL_INFO
#endif

/* Compile-time configuration validation */
#if DEBUG_ENABLE != 0 && DEBUG_ENABLE != 1
#error "DEBUG_ENABLE must be 0 or 1"
#endif

#if LOG_LEVEL < LOG_LEVEL_ERROR || LOG_LEVEL > LOG_LEVEL_INFO
#error "Invalid LOG_LEVEL"
#endif

/* Set register bits */
#define SET_BITS(reg, mask) do { \
    (reg) |= (uint32_t)(mask); \
} while (0)

/* Clear register bits */
#define CLEAR_BITS(reg, mask) do { \
    (reg) &= (uint32_t)~(uint32_t)(mask); \
} while (0)

/* Reset multiple variables */
#define RESET_VARIABLES(a, b) do { \
    (a) = 0U; \
    (b) = 0U; \
} while (0)

/* Information logging */
#if DEBUG_ENABLE && LOG_LEVEL >= LOG_LEVEL_INFO

#define LOG_INFO(...) do { \
    printf("[INFO] "); \
    printf(__VA_ARGS__); \
    putchar('\n'); \
} while (0)

#else

#define LOG_INFO(...) do { } while (0)

#endif

/* Warning logging */
#if DEBUG_ENABLE && LOG_LEVEL >= LOG_LEVEL_WARNING

#define LOG_WARNING(...) do { \
    printf("[WARNING] "); \
    printf(__VA_ARGS__); \
    putchar('\n'); \
} while (0)

#else

#define LOG_WARNING(...) do { } while (0)

#endif

/* Error logging with source location */
#if DEBUG_ENABLE && LOG_LEVEL >= LOG_LEVEL_ERROR

#define LOG_ERROR(...) do { \
    printf("[ERROR] %s:%d: ", __FILE__, __LINE__); \
    printf(__VA_ARGS__); \
    putchar('\n'); \
} while (0)

#else

#define LOG_ERROR(...) do { } while (0)

#endif

/* Private condition failure counter */
static uint32_t condition_failures = 0U;

/* Non-terminating condition check */
#define CHECK_CONDITION(condition) do { \
    if (!(condition)) { \
        if (condition_failures < UINT32_MAX) \
            ++condition_failures; \
        LOG_ERROR("Condition failed: %s", #condition); \
    } \
} while (0)

/* Test statement macros */
void Macro_TestStatements(void)
{
    uint32_t sensor_value = 250U;
    uint32_t error_count = 5U;

    volatile uint32_t control_reg = 0U;

    puts("--- Statement Macro Operations ---\n");

    printf("Initial Register : 0x%08" PRIX32 "\n",
           control_reg);

    /* Set register bits */
    SET_BITS(control_reg, 0x05U);

    assert(control_reg == 0x05U);

    printf("Set Bits         : 0x%08" PRIX32 "\n",
           control_reg);

    /* Clear register bits */
    CLEAR_BITS(control_reg, 0x01U);

    assert(control_reg == 0x04U);

    printf("Clear Bits       : 0x%08" PRIX32 "\n",
           control_reg);

    puts("\nBefore Reset:");

    printf("Sensor Value     : %" PRIu32 "\n",
           sensor_value);

    printf("Error Count      : %" PRIu32 "\n",
           error_count);

    /* Verify if-else compatibility */
    if (error_count != 0U)
        RESET_VARIABLES(sensor_value, error_count);
    else
        SET_BITS(control_reg, 0x80U);

    assert(sensor_value == 0U && error_count == 0U);

    assert(control_reg == 0x04U);

    puts("\nAfter Reset:");

    printf("Sensor Value     : %" PRIu32 "\n",
           sensor_value);

    printf("Error Count      : %" PRIu32 "\n",
           error_count);

    /* Verify else branch */
    if (error_count != 0U)
        RESET_VARIABLES(sensor_value, error_count);
    else
        SET_BITS(control_reg, 0x80U);

    assert(control_reg == 0x84U);

    /* Verify unrelated bit preservation */
    CLEAR_BITS(control_reg, 0x04U);

    assert(control_reg == 0x80U);
}

/* Test diagnostic logging */
void Diagnostic_TestLogging(void)
{
    puts("\n--- Diagnostic Logging ---\n");

    LOG_INFO("System initialized");

    LOG_INFO("Sensor value: %u", 250U);

    LOG_WARNING("Temperature limit reached");

    LOG_ERROR("Sensor communication failed");
}

/* Test condition checking */
void Diagnostic_TestConditions(void)
{
    uint32_t sensor_value = 250U;
    uint32_t count = 0U;

    condition_failures = 0U;

    puts("\n--- Condition Checking ---\n");

    /* Successful condition */
    CHECK_CONDITION(sensor_value > 100U);

    assert(condition_failures == 0U);

    /* Failed condition */
    CHECK_CONDITION(sensor_value < 100U);

    assert(condition_failures == 1U);

    /* Single evaluation test */
    CHECK_CONDITION(count++ == 0U);

    assert(count == 1U && condition_failures == 1U);

    printf("Condition Failures: %" PRIu32 "\n",
           condition_failures);
}

/* Test diagnostic argument evaluation */
void Diagnostic_TestSideEffects(void)
{
    uint32_t info = 0U;
    uint32_t warning = 0U;
    uint32_t error = 0U;

    puts("\n--- Side Effect Test ---\n");

    LOG_INFO("INFO argument: %" PRIu32, ++info);

    LOG_WARNING("WARNING argument: %" PRIu32,
                ++warning);

    LOG_ERROR("ERROR argument: %" PRIu32, ++error);

    /* Verify configured log-level behavior */
    assert(info ==
           (uint32_t)(DEBUG_ENABLE &&
                      LOG_LEVEL >= LOG_LEVEL_INFO));

    assert(warning ==
           (uint32_t)(DEBUG_ENABLE &&
                      LOG_LEVEL >= LOG_LEVEL_WARNING));

    assert(error ==
           (uint32_t)(DEBUG_ENABLE &&
                      LOG_LEVEL >= LOG_LEVEL_ERROR));

    printf("Diagnostic Argument Evaluations: %" PRIu32 "\n",
           info);

    printf("INFO: %" PRIu32
           " | WARNING: %" PRIu32
           " | ERROR: %" PRIu32 "\n",
           info, warning, error);
}

/* Main function */
int main(void)
{
    puts("--- Statement Macros and Variadic Diagnostics ---\n");

    Macro_TestStatements();

    Diagnostic_TestLogging();

    Diagnostic_TestConditions();

    Diagnostic_TestSideEffects();

    puts("\n--- Verification ---\n");

    puts("Statement Macro Test     : PASSED");
    puts("If-Else Compatibility    : PASSED");
    puts("Register Operation Test  : PASSED");
    puts("Variable Reset Test      : PASSED");
    puts("Condition Checking Test  : PASSED");
    puts("Log Filtering Test       : PASSED");
    puts("Side Effect Test         : PASSED");

    puts("\nDiagnostic Macro Status: COMPLETED");

    return 0;
}