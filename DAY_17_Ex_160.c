/*

Exercise 160: 
	X-Macros — Configuration and Lookup Table Generation
Difficulty: 
	Advanced
Concepts: 
	X-macros, configuration structures, enumeration generation, lookup tables, designated initializers and compile-time validation.

1. Objective
	Develop a multi-channel industrial sensor configuration system using X-macros to automatically generate sensor identifiers, configuration structures and lookup tables from a single master definition list.

*/

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <inttypes.h>
#include <stdlib.h>

/* Negative compilation tests (optional). */
#ifdef TEST_DUPLICATE_CHANNEL
#define PRESSURE_CHANNEL 2U
#else
#define PRESSURE_CHANNEL 3U
#endif

#ifdef TEST_INVALID_LIMITS
#define TEMP_MAX (-401)
#else
#define TEMP_MAX 1250
#endif

/* Single source of truth: name, channel, interval, min, max, unit. */
#define SENSOR_LIST(X) \
    X(TEMPERATURE, 0U, 100U, -400, TEMP_MAX, "C") \
    X(VOLTAGE,     1U, 200U, 0, 5000, "mV") \
    X(CURRENT,     2U, 100U, -10000, 10000, "mA") \
    X(PRESSURE, PRESSURE_CHANNEL, 500U, 0, 200000, "Pa")

/* Generate sensor IDs. */
#define GENERATE_ENUM(n, ch, ms, lo, hi, u) SENSOR_##n,
typedef enum
{
    SENSOR_LIST(GENERATE_ENUM)
    SENSOR_COUNT
} SensorId_t;
#undef GENERATE_ENUM

typedef struct
{
    const char *name;
    uint8_t channel;
    uint32_t interval_ms;
    int32_t min_value;
    int32_t max_value;
    const char *unit;
} SensorConfig_t;

typedef enum
{
    STATUS_SUCCESS,
    STATUS_NULL_POINTER,
    STATUS_INVALID_ID,
    STATUS_INVALID_CHANNEL,
    STATUS_INVALID_VALUE
} Status_t;

/* Generate compile-time configuration checks. */
#define VALIDATE_CONFIG(n, ch, ms, lo, hi, u) \
    _Static_assert((uintmax_t)(ch) < SENSOR_COUNT && \
                   (uintmax_t)(ch) <= UINT8_MAX, "Invalid channel: " #n); \
    _Static_assert((ms) > 0 && (uintmax_t)(ms) <= UINT32_MAX, \
                   "Invalid interval: " #n); \
    _Static_assert((lo) >= INT32_MIN && (hi) <= INT32_MAX && \
                   (lo) <= (hi), "Invalid limits: " #n);
SENSOR_LIST(VALIDATE_CONFIG)
#undef VALIDATE_CONFIG

/* Generate read-only configuration table. */
#define GENERATE_CONFIG(n, ch, ms, lo, hi, u) \
    [SENSOR_##n] = {#n, ch, ms, lo, hi, u},
static const SensorConfig_t sensor_configs[] = {
    SENSOR_LIST(GENERATE_CONFIG)
};
#undef GENERATE_CONFIG

/* Generate channel-to-ID lookup table. */
#define GENERATE_LOOKUP(n, ch, ms, lo, hi, u) \
    [ch] = SENSOR_##n,
static const SensorId_t channel_lookup[] = {
    SENSOR_LIST(GENERATE_LOOKUP)
};
#undef GENERATE_LOOKUP

#define ARRAY_SIZE(a) (sizeof(a) / sizeof((a)[0]))
_Static_assert(ARRAY_SIZE(sensor_configs) == SENSOR_COUNT,
               "Configuration table size mismatch");
_Static_assert(ARRAY_SIZE(channel_lookup) == SENSOR_COUNT,
               "Channel table size mismatch");

bool Sensor_IsValid(SensorId_t id)
{
    return (uintmax_t)id < (uintmax_t)SENSOR_COUNT;
}

Status_t Sensor_GetConfig(SensorId_t id,
                          const SensorConfig_t **config)
{
    if (config == NULL)
        return STATUS_NULL_POINTER;
    if (!Sensor_IsValid(id))
        return STATUS_INVALID_ID;

    *config = &sensor_configs[(size_t)id];
    return STATUS_SUCCESS;
}

Status_t Sensor_FindByChannel(uint8_t channel, SensorId_t *id)
{
    if (id == NULL)
        return STATUS_NULL_POINTER;

    /* Duplicate channel definitions generate duplicate case labels. */
    switch (channel)
    {
#define GENERATE_CASE(n, ch, ms, lo, hi, u) case ch:
        SENSOR_LIST(GENERATE_CASE)
#undef GENERATE_CASE
            *id = channel_lookup[channel];
            return STATUS_SUCCESS;
        default:
            return STATUS_INVALID_CHANNEL;
    }
}

Status_t Sensor_ValidateMeasurement(SensorId_t id, int32_t value)
{
    const SensorConfig_t *config;
    Status_t result = Sensor_GetConfig(id, &config);
    if (result != STATUS_SUCCESS)
        return result;
    if (value < config->min_value || value > config->max_value)
        return STATUS_INVALID_VALUE;
    return STATUS_SUCCESS;
}

void Sensor_PrintConfig(SensorId_t id)
{
    const SensorConfig_t *c;
    if (Sensor_GetConfig(id, &c) != STATUS_SUCCESS)
        return;

    printf("%-4zu%-13s%-4u%-10" PRIu32 "%-9" PRId32
           "%-9" PRId32 "%s\n", (size_t)id, c->name,
           (unsigned)c->channel, c->interval_ms,
           c->min_value, c->max_value, c->unit);
}

void Sensor_PrintAll(void)
{
    puts("ID  Name         CH  Interval  Minimum  Maximum  Unit");
    for (size_t i = 0U; i < SENSOR_COUNT; ++i)
        Sensor_PrintConfig((SensorId_t)i);
    printf("Total Sensors: %zu\n", ARRAY_SIZE(sensor_configs));
}

/* Temperature uses integer-only fixed-point formatting. */
static void PrintMeasurement(SensorId_t id, int32_t value)
{
    const SensorConfig_t *c;
    if (Sensor_GetConfig(id, &c) != STATUS_SUCCESS)
        return;
    printf("%-12s: ", c->name);
    if (id == SENSOR_TEMPERATURE)
    {
        int64_t magnitude = value;
        if (magnitude < 0)
        {
            putchar('-');
            magnitude = -magnitude;
        }
        printf("%" PRId64 ".%" PRId64 " %s", magnitude / 10,
               magnitude % 10, c->unit);
    }
    else
        printf("%" PRId32 " %s", value, c->unit);

    puts(Sensor_ValidateMeasurement(id, value) == STATUS_SUCCESS
         ? "  VALID" : "  INVALID_VALUE");
}

/* Always-active checks. */
#define CHECK(c) do { \
    if (!(c)) { \
        fprintf(stderr, "Test failed at line %d: %s\n", __LINE__, #c); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

static void Test(void)
{
    for (size_t i = 0U; i < SENSOR_COUNT; ++i)
    {
        SensorId_t id = (SensorId_t)i, found = SENSOR_COUNT;
        const SensorConfig_t *c = NULL;
        CHECK(Sensor_GetConfig(id, &c) == STATUS_SUCCESS);
        CHECK(Sensor_FindByChannel(c->channel, &found) == STATUS_SUCCESS);
        CHECK(found == id);
        CHECK(Sensor_ValidateMeasurement(id, c->min_value) == STATUS_SUCCESS);
        CHECK(Sensor_ValidateMeasurement(id, c->max_value) == STATUS_SUCCESS);
        if (c->min_value > INT32_MIN)
            CHECK(Sensor_ValidateMeasurement(id, c->min_value - 1) == STATUS_INVALID_VALUE);
        if (c->max_value < INT32_MAX)
            CHECK(Sensor_ValidateMeasurement(id, c->max_value + 1) == STATUS_INVALID_VALUE);
    }

    const SensorConfig_t *config = &sensor_configs[SENSOR_VOLTAGE];
    const SensorConfig_t *saved = config;
    SensorId_t id = SENSOR_CURRENT;
    CHECK(Sensor_GetConfig(SENSOR_COUNT, &config) == STATUS_INVALID_ID);
    CHECK(Sensor_GetConfig((SensorId_t)-1, &config) == STATUS_INVALID_ID);
    CHECK(config == saved);
    CHECK(Sensor_FindByChannel(5U, &id) == STATUS_INVALID_CHANNEL);
    CHECK(Sensor_FindByChannel(UINT8_MAX, &id) == STATUS_INVALID_CHANNEL);
    CHECK(id == SENSOR_CURRENT);
    CHECK(Sensor_GetConfig(SENSOR_VOLTAGE, NULL) == STATUS_NULL_POINTER);
    CHECK(Sensor_FindByChannel(0U, NULL) == STATUS_NULL_POINTER);
    CHECK(Sensor_ValidateMeasurement(SENSOR_COUNT, 0) == STATUS_INVALID_ID);
    puts("All included checks: PASSED");
}

int main(void)
{
    const int32_t measurements[] = {
        [SENSOR_TEMPERATURE] = 365,
        [SENSOR_VOLTAGE] = 3300,
        [SENSOR_CURRENT] = -1500,
        [SENSOR_PRESSURE] = 101325
    };
    _Static_assert(ARRAY_SIZE(measurements) == SENSOR_COUNT,
                   "Measurement table size mismatch");

    puts("--- X-Macros: Configuration and Lookup Table Generation ---");
    puts("\n--- Generated Sensor Configuration ---");
    Sensor_PrintAll();

    puts("\n--- Channel Lookup ---");
    for (size_t ch = 0U; ch < SENSOR_COUNT; ++ch)
    {
        SensorId_t id;
        const SensorConfig_t *c;
        CHECK(Sensor_FindByChannel((uint8_t)ch, &id) == STATUS_SUCCESS);
        CHECK(Sensor_GetConfig(id, &c) == STATUS_SUCCESS);
        printf("Channel %zu : %s\n", ch, c->name);
    }
    SensorId_t id = SENSOR_COUNT;
    CHECK(Sensor_FindByChannel(5U, &id) == STATUS_INVALID_CHANNEL);
    puts("Channel 5 : INVALID_CHANNEL");

    puts("\n--- Measurement Validation ---");
    for (size_t i = 0U; i < SENSOR_COUNT; ++i)
    {
        CHECK(Sensor_ValidateMeasurement((SensorId_t)i, measurements[i]) == STATUS_SUCCESS);
        PrintMeasurement((SensorId_t)i, measurements[i]);
    }
    puts("\n--- Invalid Measurement Test ---");
    CHECK(Sensor_ValidateMeasurement(SENSOR_TEMPERATURE, 1500) == STATUS_INVALID_VALUE);
    CHECK(Sensor_ValidateMeasurement(SENSOR_VOLTAGE, 6000) == STATUS_INVALID_VALUE);
    PrintMeasurement(SENSOR_TEMPERATURE, 1500);
    PrintMeasurement(SENSOR_VOLTAGE, 6000);

    puts("\n--- Verification ---");
    Test();
    puts("X-Macro Configuration Status: COMPLETED");
    return EXIT_SUCCESS;
}
