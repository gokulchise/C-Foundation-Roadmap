/*

Exercise 148: Nested Structures and Arrays of Structures
Difficulty: Intermediate to Advanced
Concepts: Nested structures, arrays of structures, structure pointers, designated initialization and data management.


1. Objective
Develop a multi-sensor management system using nested structures to store sensor configuration, live measurements and diagnostic information for multiple industrial sensors.

*/

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <inttypes.h>
#include <stdlib.h>

#define SENSOR_COUNT 4U
#define ADC_MAX_VALUE 4095U

typedef enum {
    SENSOR_TEMPERATURE, SENSOR_VOLTAGE,
    SENSOR_CURRENT, SENSOR_PRESSURE
} SensorType_t;

typedef enum {
    STATUS_SUCCESS, STATUS_NULL_POINTER, STATUS_INVALID_ID,
    STATUS_INVALID_TYPE, STATUS_INVALID_VALUE, STATUS_DUPLICATE_ID,
    STATUS_SENSOR_NOT_FOUND, STATUS_SENSOR_DISABLED,
    STATUS_COUNTER_OVERFLOW
} Status_t;

typedef struct {
    uint8_t sensor_id;
    SensorType_t type;
    uint16_t threshold;
    bool enabled;
} SensorConfig_t;

typedef struct {
    uint16_t adc_value;
    uint32_t timestamp;
} SensorMeasurement_t;

typedef struct {
    uint32_t sample_count;
    uint32_t alarm_count;
    bool alarm_active;
} SensorDiagnostic_t;

typedef struct {
    SensorConfig_t config;
    SensorMeasurement_t measurement;
    SensorDiagnostic_t diagnostic;
} Sensor_t;

Status_t Sensor_Init(Sensor_t *sensor, const SensorConfig_t *config)
{
    if (sensor == NULL || config == NULL)
        return STATUS_NULL_POINTER;
    if (config->sensor_id == 0U)
        return STATUS_INVALID_ID;
    if (config->type < SENSOR_TEMPERATURE ||
        config->type > SENSOR_PRESSURE)
        return STATUS_INVALID_TYPE;
    if (config->threshold > ADC_MAX_VALUE)
        return STATUS_INVALID_VALUE;

    Sensor_t temp = {0};
    temp.config = *config;
    *sensor = temp;
    return STATUS_SUCCESS;
}

Status_t Sensor_FindByID(Sensor_t *sensors, size_t count,
                         uint8_t sensor_id, Sensor_t **result)
{
    if (sensors == NULL || result == NULL)
        return STATUS_NULL_POINTER;
    if (sensor_id == 0U)
        return STATUS_INVALID_ID;

    Sensor_t *found = NULL;
    for (size_t i = 0U; i < count; ++i) {
        if (sensors[i].config.sensor_id == sensor_id) {
            if (found != NULL)
                return STATUS_DUPLICATE_ID;
            found = &sensors[i];
        }
    }
    if (found == NULL)
        return STATUS_SENSOR_NOT_FOUND;
    *result = found;
    return STATUS_SUCCESS;
}

Status_t Sensor_UpdateMeasurement(Sensor_t *sensor,
                                   uint16_t adc_value,
                                   uint32_t timestamp)
{
    if (sensor == NULL)
        return STATUS_NULL_POINTER;
    if (adc_value > ADC_MAX_VALUE)
        return STATUS_INVALID_VALUE;
    if (!sensor->config.enabled)
        return STATUS_SENSOR_DISABLED;

    bool alarm = adc_value >= sensor->config.threshold;
    if (sensor->diagnostic.sample_count == UINT32_MAX ||
        (alarm && sensor->diagnostic.alarm_count == UINT32_MAX))
        return STATUS_COUNTER_OVERFLOW;

    sensor->measurement.adc_value = adc_value;
    sensor->measurement.timestamp = timestamp;
    ++sensor->diagnostic.sample_count;
    if (alarm)
        ++sensor->diagnostic.alarm_count;
    sensor->diagnostic.alarm_active = alarm;
    return STATUS_SUCCESS;
}

Status_t Sensor_SetThreshold(Sensor_t *sensor, uint16_t threshold)
{
    if (sensor == NULL)
        return STATUS_NULL_POINTER;
    if (threshold > ADC_MAX_VALUE)
        return STATUS_INVALID_VALUE;

    sensor->config.threshold = threshold;
    sensor->diagnostic.alarm_active = sensor->config.enabled &&
        sensor->measurement.adc_value >= threshold;
    return STATUS_SUCCESS;
}

Status_t Sensor_SetEnabled(Sensor_t *sensor, bool enabled)
{
    if (sensor == NULL)
        return STATUS_NULL_POINTER;
    if (!enabled || !sensor->config.enabled)
        sensor->diagnostic.alarm_active = false;
    sensor->config.enabled = enabled;
    return STATUS_SUCCESS;
}

Status_t Sensor_ResetDiagnostics(Sensor_t *sensor)
{
    if (sensor == NULL)
        return STATUS_NULL_POINTER;
    sensor->diagnostic.sample_count = 0U;
    sensor->diagnostic.alarm_count = 0U;
    return STATUS_SUCCESS;
}

static const char *Sensor_TypeName(SensorType_t type)
{
    switch (type) {
        case SENSOR_TEMPERATURE: return "Temperature";
        case SENSOR_VOLTAGE:     return "Voltage";
        case SENSOR_CURRENT:     return "Current";
        case SENSOR_PRESSURE:    return "Pressure";
        default:                 return "Unknown";
    }
}

static const char *Sensor_State(const Sensor_t *sensor)
{
    if (!sensor->config.enabled)
        return "DISABLED";
    return sensor->diagnostic.alarm_active ? "ALARM" : "NORMAL";
}

void Sensor_PrintAll(const Sensor_t *sensors, size_t count)
{
    if (sensors == NULL)
        return;
    puts("ID  Type         ADC   Threshold Samples Alarms Status");
    for (size_t i = 0U; i < count; ++i) {
        const Sensor_t *s = &sensors[i];
        printf("%-4u%-13s%-6u%-10u%-8" PRIu32 "%-7" PRIu32 "%s\n",
               (unsigned)s->config.sensor_id,
               Sensor_TypeName(s->config.type),
               (unsigned)s->measurement.adc_value,
               (unsigned)s->config.threshold,
               s->diagnostic.sample_count,
               s->diagnostic.alarm_count, Sensor_State(s));
    }
}

#define CHECK(c) do { \
    if (!(c)) { \
        fprintf(stderr, "Test failed: %s (line %d)\n", #c, __LINE__); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

static bool Sensor_Equal(const Sensor_t *a, const Sensor_t *b)
{
    return a->config.sensor_id == b->config.sensor_id &&
        a->config.type == b->config.type &&
        a->config.threshold == b->config.threshold &&
        a->config.enabled == b->config.enabled &&
        a->measurement.adc_value == b->measurement.adc_value &&
        a->measurement.timestamp == b->measurement.timestamp &&
        a->diagnostic.sample_count == b->diagnostic.sample_count &&
        a->diagnostic.alarm_count == b->diagnostic.alarm_count &&
        a->diagnostic.alarm_active == b->diagnostic.alarm_active;
}

static void Sensor_Test(Sensor_t *sensors)
{
    Sensor_t s = sensors[0];
    Sensor_t saved = s;
    Sensor_t *found = &sensors[0];
    SensorConfig_t config = s.config;

    CHECK(Sensor_FindByID(sensors, SENSOR_COUNT, 2U, &found)
          == STATUS_SUCCESS && found == &sensors[1]);
    CHECK(Sensor_FindByID(sensors, SENSOR_COUNT, 10U, &found)
          == STATUS_SENSOR_NOT_FOUND);
    CHECK(Sensor_FindByID(sensors, SENSOR_COUNT, 0U, &found)
          == STATUS_INVALID_ID);
    Sensor_t duplicate[2] = {s, s};
    CHECK(Sensor_FindByID(duplicate, 2U, s.config.sensor_id, &found)
          == STATUS_DUPLICATE_ID);
    CHECK(found == &sensors[1]);

    config.sensor_id = 0U;
    CHECK(Sensor_Init(&s, &config) == STATUS_INVALID_ID);
    config = s.config;
    config.type = (SensorType_t)99;
    CHECK(Sensor_Init(&s, &config) == STATUS_INVALID_TYPE);
    config = s.config;
    config.threshold = 5000U;
    CHECK(Sensor_Init(&s, &config) == STATUS_INVALID_VALUE);
    CHECK(Sensor_UpdateMeasurement(&s, 5000U, 0U)
          == STATUS_INVALID_VALUE);
    CHECK(Sensor_SetThreshold(&s, 5000U) == STATUS_INVALID_VALUE);
    CHECK(Sensor_Equal(&s, &saved));

    CHECK(Sensor_SetEnabled(&s, false) == STATUS_SUCCESS);
    saved = s;
    CHECK(Sensor_UpdateMeasurement(&s, 4095U, 2000U)
          == STATUS_SENSOR_DISABLED);
    CHECK(Sensor_Equal(&s, &saved));
    CHECK(Sensor_SetEnabled(&s, true) == STATUS_SUCCESS);
    CHECK(!s.diagnostic.alarm_active);
    CHECK(Sensor_SetThreshold(&s, 4095U) == STATUS_SUCCESS);
    CHECK(Sensor_UpdateMeasurement(&s, 4095U, 2000U)
          == STATUS_SUCCESS && s.diagnostic.alarm_active);
    CHECK(s.diagnostic.alarm_count == 1U);
    CHECK(Sensor_SetEnabled(&s, false) == STATUS_SUCCESS &&
          !s.diagnostic.alarm_active);
    CHECK(Sensor_SetEnabled(&s, true) == STATUS_SUCCESS &&
          !s.diagnostic.alarm_active);

    s.diagnostic.sample_count = UINT32_MAX;
    saved = s;
    CHECK(Sensor_UpdateMeasurement(&s, 0U, 3000U)
          == STATUS_COUNTER_OVERFLOW);
    CHECK(Sensor_Equal(&s, &saved));
    s.diagnostic.sample_count = 0U;
    s.diagnostic.alarm_count = UINT32_MAX;
    saved = s;
    CHECK(Sensor_UpdateMeasurement(&s, 4095U, 3000U)
          == STATUS_COUNTER_OVERFLOW);
    CHECK(Sensor_Equal(&s, &saved));

    CHECK(Sensor_Init(NULL, &config) == STATUS_NULL_POINTER);
    CHECK(Sensor_Init(&s, NULL) == STATUS_NULL_POINTER);
    CHECK(Sensor_FindByID(NULL, 4U, 1U, &found) == STATUS_NULL_POINTER);
    CHECK(Sensor_FindByID(sensors, 4U, 1U, NULL) == STATUS_NULL_POINTER);
    CHECK(Sensor_UpdateMeasurement(NULL, 0U, 0U) == STATUS_NULL_POINTER);
    CHECK(Sensor_SetThreshold(NULL, 0U) == STATUS_NULL_POINTER);
    CHECK(Sensor_SetEnabled(NULL, true) == STATUS_NULL_POINTER);
    CHECK(Sensor_ResetDiagnostics(NULL) == STATUS_NULL_POINTER);
    Sensor_PrintAll(NULL, 4U);
    CHECK(Sensor_Equal(&s, &saved));
}

int main(void)
{
    const SensorConfig_t configs[SENSOR_COUNT] = {
        {1U, SENSOR_TEMPERATURE, 2000U, true},
        {2U, SENSOR_VOLTAGE,     3000U, true},
        {3U, SENSOR_CURRENT,     2500U, true},
        {4U, SENSOR_PRESSURE,    1500U, false}
    };
    const struct {
        uint8_t id;
        uint16_t adc;
        uint32_t time;
        Status_t status;
        bool alarm;
    } updates[] = {
        {1U, 1800U, 1000U, STATUS_SUCCESS, false},
        {1U, 2200U, 1100U, STATUS_SUCCESS, true},
        {2U, 3100U, 1200U, STATUS_SUCCESS, true},
        {3U, 2400U, 1300U, STATUS_SUCCESS, false},
        {3U, 2800U, 1400U, STATUS_SUCCESS, true},
        {4U, 1600U, 1500U, STATUS_SENSOR_DISABLED, false}
    };
    Sensor_t sensors[SENSOR_COUNT];
    Sensor_t *sensor = NULL;

    puts("--- Nested Structures and Arrays of Structures ---\n");
    for (size_t i = 0U; i < SENSOR_COUNT; ++i) {
        CHECK(Sensor_Init(&sensors[i], &configs[i]) == STATUS_SUCCESS);
        CHECK(sensors[i].measurement.adc_value == 0U &&
              sensors[i].diagnostic.sample_count == 0U &&
              !sensors[i].diagnostic.alarm_active);
    }
    puts("Sensor Initialization: SUCCESS");
    puts("\n--- Measurement Processing ---\n");
    for (size_t i = 0U; i < sizeof(updates)/sizeof(updates[0]); ++i) {
        CHECK(Sensor_FindByID(sensors, SENSOR_COUNT, updates[i].id,
                              &sensor) == STATUS_SUCCESS);
        Sensor_t saved = *sensor;
        Status_t status = Sensor_UpdateMeasurement(sensor,
                              updates[i].adc, updates[i].time);
        CHECK(status == updates[i].status);
        printf("Sensor %u: ", (unsigned)updates[i].id);
        if (status == STATUS_SUCCESS) {
            CHECK(sensor->diagnostic.alarm_active == updates[i].alarm);
            CHECK(sensor->measurement.timestamp == updates[i].time);
            printf("%u - %s\n", (unsigned)updates[i].adc, Sensor_State(sensor));
        } else {
            CHECK(Sensor_Equal(sensor, &saved));
            puts("SENSOR_DISABLED");
        }
    }
    const uint32_t counts[] = {2U, 1U, 2U, 0U};
    const uint32_t alarms[] = {1U, 1U, 1U, 0U};
    for (size_t i = 0U; i < SENSOR_COUNT; ++i) {
        CHECK(sensors[i].diagnostic.sample_count == counts[i]);
        CHECK(sensors[i].diagnostic.alarm_count == alarms[i]);
    }
    puts("\n--- Sensor Report ---\n");
    Sensor_PrintAll(sensors, SENSOR_COUNT);
    puts("\n--- Sensor Configuration Update ---\n");
    CHECK(Sensor_SetThreshold(&sensors[0], 2300U) == STATUS_SUCCESS);
    CHECK(!sensors[0].diagnostic.alarm_active &&
          sensors[0].diagnostic.alarm_count == 1U);
    printf("Sensor 1 Threshold: %u\n", (unsigned)sensors[0].config.threshold);
    printf("Sensor 1 Status   : %s\n", Sensor_State(&sensors[0]));
    CHECK(Sensor_SetEnabled(&sensors[3], true) == STATUS_SUCCESS);
    CHECK(Sensor_UpdateMeasurement(&sensors[3], 1600U, 1500U) == STATUS_SUCCESS);
    puts("\nSensor 4 Enabled  : SUCCESS");
    printf("Sensor 4 ADC      : %u\n", (unsigned)sensors[3].measurement.adc_value);
    printf("Sensor 4 Status   : %s\n", Sensor_State(&sensors[3]));
    puts("\n--- Diagnostic Reset ---\n");
    Sensor_t saved = sensors[0];
    saved.diagnostic.sample_count = 0U;
    saved.diagnostic.alarm_count = 0U;
    CHECK(Sensor_ResetDiagnostics(&sensors[0]) == STATUS_SUCCESS);
    CHECK(Sensor_Equal(&sensors[0], &saved));
    printf("Sensor 1 Sample Count: %" PRIu32 "\n", sensors[0].diagnostic.sample_count);
    printf("Sensor 1 Alarm Count : %" PRIu32 "\n", sensors[0].diagnostic.alarm_count);
    Sensor_Test(sensors);
    puts("\nAll sensor checks: PASSED");
    puts("Sensor Management Status: COMPLETED");
    return EXIT_SUCCESS;
}
