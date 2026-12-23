#include "sensor.h"
#include "telemetry.h"
#include "platform.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#define CHECK(c) do { if (!(c)) { fprintf(stderr, "Check failed at line %d: %s\n", __LINE__, #c); exit(EXIT_FAILURE); } } while (0)
#define OK(call) CHECK((call) == STATUS_SUCCESS)
static const SensorConfig_t configs[SENSOR_COUNT] = {
    {1U, SENSOR_TEMPERATURE, 100U, -400, 800, true},
    {2U, SENSOR_VOLTAGE, 200U, 3000, 3600, true},
    {3U, SENSOR_CURRENT, 100U, -5000, 5000, true},
    {4U, SENSOR_PRESSURE, 500U, 80000, 120000, true}
};
static const int32_t samples[SENSOR_COUNT] = {365, 3300, -1500, 101325};
static void FixChecksum(uint8_t *b)
{
    uint32_t sum = 0U;
    for (size_t i = 0; i < FRAME_SIZE - 1U; ++i) sum += b[i];
    b[16] = (uint8_t)sum;
}
static void CheckRoundTrip(const Sensor_t *s)
{
    uint8_t b[FRAME_SIZE], id = 0, status = 0;
    size_t n = 0;
    SensorMeasurement_t m;
    int32_t a, v;
    OK(Telemetry_Serialize(s, b, sizeof b, &n));
    OK(Telemetry_Deserialize(b, n, &m, &id, &status));
    OK(Sensor_ReadMeasurement(&m, &v));
    OK(Sensor_GetMeasurement(s, &a));
    CHECK(a == v && m.type == s->measurement.type && m.timestamp == s->measurement.timestamp &&
          id == s->config.sensor_id && status == (uint8_t)s->diagnostic.status_register);
}
static void Test(void)
{
    Sensor_t s;
    OK(Sensor_Init(&s, &configs[0]));
    int32_t value = 99;
    CHECK(Sensor_GetMeasurement(&s, &value) == STATUS_NOT_READY && value == 99);
    SensorConfig_t invalid = configs[0];
    invalid.sensor_id = 0;
    CHECK(Sensor_Init(&s, &invalid) == STATUS_INVALID_ID && s.config.sensor_id == 1);
    invalid = configs[0]; invalid.type = SENSOR_NONE;
    CHECK(Sensor_ValidateConfig(&invalid) == STATUS_INVALID_TYPE);
    invalid = configs[0]; invalid.upper_limit = 1300;
    CHECK(Sensor_ValidateConfig(&invalid) == STATUS_INVALID_CONFIG);
    CHECK(Sensor_SetInterval(&s, 9) == STATUS_INVALID_CONFIG && s.config.interval_ms == 100);
    OK(Sensor_SetInterval(&s, MIN_INTERVAL_MS)); OK(Sensor_SetInterval(&s, MAX_INTERVAL_MS));
    CHECK(Sensor_SetInterval(&s, MAX_INTERVAL_MS + 1U) == STATUS_INVALID_CONFIG);
    Sensor_t list[2] = {s, s}; Sensor_t *found = &s;
    CHECK(Sensor_Find(list, 2, 1, &found) == STATUS_DUPLICATE_ID && found == &s);
    CHECK(Sensor_Find(list, 2, 2, &found) == STATUS_SENSOR_NOT_FOUND && found == &s);
    CHECK(Sensor_Find(list, 2, 0, &found) == STATUS_INVALID_ID);
    s.diagnostic.status_register |= UINT32_C(0xA5A50000);
    OK(Sensor_SetCommunication(&s, true));
    OK(Sensor_SetEnabled(&s, false));
    CHECK(Sensor_SetMode(&s, MODE_RUNNING) == STATUS_SENSOR_DISABLED);
    CHECK(Sensor_UpdateMeasurement(&s, SENSOR_TEMPERATURE, 10, 1) == STATUS_SENSOR_DISABLED);
    OK(Sensor_SetEnabled(&s, true));
    CHECK(Sensor_SetMode(&s, (SensorMode_t)4) == STATUS_INVALID_MODE);
    CHECK(Sensor_UpdateMeasurement(&s, SENSOR_NONE, 10, 1) == STATUS_INVALID_TYPE);
    CHECK(Sensor_UpdateMeasurement(&s, SENSOR_VOLTAGE, 10, 1) == STATUS_TYPE_MISMATCH);
    CHECK(Sensor_UpdateMeasurement(&s, SENSOR_TEMPERATURE, 1500, 1) == STATUS_INVALID_VALUE);
    CHECK(s.diagnostic.sample_count == 0);
    s.config.lower_limit = 0; /* Valid test configuration, before first sample. */
    OK(Sensor_UpdateMeasurement(&s, SENSOR_TEMPERATURE, -200, 1));
    CHECK((s.diagnostic.status_register & STATUS_LOW_MASK) != 0U && s.diagnostic.fault_count == 1);
    CHECK(Sensor_ClearFaults(&s) == STATUS_FAULT_ACTIVE);
    CHECK(Sensor_SetMode(&s, MODE_RUNNING) == STATUS_FAULT_ACTIVE);
    OK(Sensor_UpdateMeasurement(&s, SENSOR_TEMPERATURE, 950, 2));
    CHECK((s.diagnostic.status_register & STATUS_LIMIT_MASK) == STATUS_LIMIT_MASK && s.diagnostic.fault_count == 1);
    OK(Sensor_ClearMeasurement(&s));
    CHECK(Sensor_ClearFaults(&s) == STATUS_NOT_READY);
    OK(Sensor_UpdateMeasurement(&s, SENSOR_TEMPERATURE, 800, 3));
    CHECK((s.diagnostic.status_register & STATUS_FAULT_MASK) != 0U);
    OK(Sensor_ClearFaults(&s));
    CHECK((s.diagnostic.status_register & (STATUS_FAULT_MASK | STATUS_LIMIT_MASK | STATUS_MODE_MASK)) == 0U);
    CHECK((s.diagnostic.status_register & STATUS_RESERVED_MASK) == UINT32_C(0xA5A50000));
    OK(Sensor_UpdateMeasurement(&s, SENSOR_TEMPERATURE, 0, 4)); /* Inclusive limits. */
    OK(Sensor_UpdateMeasurement(&s, SENSOR_TEMPERATURE, 801, 5));
    CHECK(s.diagnostic.fault_count == 2U);
    OK(Sensor_UpdateMeasurement(&s, SENSOR_TEMPERATURE, 400, 6));
    OK(Sensor_ClearFaults(&s));
    OK(Sensor_ResetCounters(&s));
    CHECK(s.diagnostic.sample_count == 0 && s.diagnostic.fault_count == 0);
    s.diagnostic.sample_count = UINT32_MAX;
    uint32_t reg = s.diagnostic.status_register;
    CHECK(Sensor_UpdateMeasurement(&s, SENSOR_TEMPERATURE, 500, 7) == STATUS_COUNTER_OVERFLOW);
    CHECK(s.diagnostic.status_register == reg && s.measurement.timestamp == 6 && s.diagnostic.sample_count == UINT32_MAX);
    s.diagnostic.sample_count = 0; s.diagnostic.fault_count = UINT32_MAX;
    CHECK(Sensor_UpdateMeasurement(&s, SENSOR_TEMPERATURE, 900, 7) == STATUS_COUNTER_OVERFLOW);
    CHECK(s.diagnostic.status_register == reg && s.measurement.timestamp == 6 && s.diagnostic.sample_count == 0 && s.diagnostic.fault_count == UINT32_MAX);
    /* All four variants, including signed current and boundary timestamps. */
    const int32_t min[] = {-400, 0, -10000, 0};
    const int32_t max[] = {1250, 5000, 10000, 200000};
    for (size_t i = 0; i < SENSOR_COUNT; ++i) {
        OK(Sensor_Init(&s, &configs[i]));
        OK(Sensor_UpdateMeasurement(&s, configs[i].type, min[i], 0)); CheckRoundTrip(&s);
        OK(Sensor_UpdateMeasurement(&s, configs[i].type, max[i], UINT32_MAX)); CheckRoundTrip(&s);
        CHECK(Sensor_UpdateMeasurement(&s, configs[i].type, min[i]-1, 0) == STATUS_INVALID_VALUE);
        CHECK(Sensor_UpdateMeasurement(&s, configs[i].type, max[i]+1, 0) == STATUS_INVALID_VALUE);
    }
    OK(Sensor_Init(&s, &configs[2]));
    OK(Sensor_UpdateMeasurement(&s, SENSOR_CURRENT, -1500, 1));
    uint8_t b[FRAME_SIZE], bad[FRAME_SIZE]; size_t n = 0;
    OK(Telemetry_Serialize(&s, b, sizeof b, &n));
    CHECK(b[8] == 0xFF && b[9] == 0xFF && b[10] == 0xFA && b[11] == 0x24);
    SensorMeasurement_t m; uint8_t id = 0, status = 0;
    OK(Telemetry_Deserialize(b, n, &m, &id, &status));
    const uint8_t saved_status = status;
    const struct {size_t index; uint8_t byte; bool fix; Status_t rc;} errors[] = {
        {0, 0xBB, false, STATUS_INVALID_HEADER}, {1, 2, false, STATUS_INVALID_VERSION},
        {11, 0, false, STATUS_CHECKSUM_ERROR}, {2, 0, true, STATUS_INVALID_ID},
        {3, 99, true, STATUS_INVALID_TYPE}, {12, 1, true, STATUS_INVALID_FRAME},
        {13, 1, true, STATUS_INVALID_FRAME}, {14, 1, true, STATUS_INVALID_FRAME},
        {15, 1, true, STATUS_INVALID_FRAME}, {15, 0xC7, true, STATUS_INVALID_FRAME},
        {8, 0x7F, true, STATUS_INVALID_VALUE}
    };
    for (size_t i = 0; i < sizeof errors / sizeof errors[0]; ++i) {
        memcpy(bad, b, sizeof b); bad[errors[i].index] = errors[i].byte;
        if (errors[i].fix) FixChecksum(bad);
        CHECK(Telemetry_Deserialize(bad, n, &m, &id, &status) == errors[i].rc);
        CHECK(m.type == SENSOR_CURRENT && m.value.current_ma == -1500 && m.timestamp == 1 && id == 3 && status == saved_status);
    }
    memcpy(bad, b, sizeof b);
    CHECK(Telemetry_Serialize(&s, bad, FRAME_SIZE-1, &n) == STATUS_BUFFER_TOO_SMALL);
    CHECK(n == FRAME_SIZE && memcmp(bad, b, sizeof b) == 0);
    CHECK(Telemetry_Deserialize(b, n-1, &m, &id, &status) == STATUS_INVALID_LENGTH);
    CHECK(Telemetry_Deserialize(b, n+1, &m, &id, &status) == STATUS_INVALID_LENGTH);
    CHECK(Telemetry_Serialize(NULL, b, sizeof b, &n) == STATUS_NULL_POINTER);
    CHECK(Telemetry_Serialize(&s, NULL, sizeof b, &n) == STATUS_NULL_POINTER);
    CHECK(Telemetry_Serialize(&s, b, sizeof b, NULL) == STATUS_NULL_POINTER);
    CHECK(Telemetry_Deserialize(NULL, n, &m, &id, &status) == STATUS_NULL_POINTER);
    CHECK(Telemetry_Deserialize(b, n, NULL, &id, &status) == STATUS_NULL_POINTER);
    CHECK(Telemetry_Deserialize(b, n, &m, NULL, &status) == STATUS_NULL_POINTER);
    CHECK(Telemetry_Deserialize(b, n, &m, &id, NULL) == STATUS_NULL_POINTER);
    CHECK(Sensor_GetMeasurement(NULL, &value) == STATUS_NULL_POINTER);
    CHECK(Sensor_GetMeasurement(&s, NULL) == STATUS_NULL_POINTER);
    CHECK(Sensor_Init(NULL, &configs[0]) == STATUS_NULL_POINTER);
    CHECK(Sensor_Init(&s, NULL) == STATUS_NULL_POINTER);
    CHECK(Sensor_ValidateConfig(NULL) == STATUS_NULL_POINTER);
    CHECK(Sensor_Find(NULL, 1, 1, &found) == STATUS_NULL_POINTER);
    CHECK(Sensor_Find(&s, 1, 1, NULL) == STATUS_NULL_POINTER);
    CHECK(Sensor_SetEnabled(NULL, true) == STATUS_NULL_POINTER);
    CHECK(Sensor_SetInterval(NULL, 10) == STATUS_NULL_POINTER);
    CHECK(Sensor_UpdateMeasurement(NULL, SENSOR_CURRENT, 0, 0) == STATUS_NULL_POINTER);
    CHECK(Sensor_ClearMeasurement(NULL) == STATUS_NULL_POINTER);
    CHECK(Sensor_SetMode(NULL, MODE_IDLE) == STATUS_NULL_POINTER);
    CHECK(Sensor_SetCommunication(NULL, true) == STATUS_NULL_POINTER);
    uint32_t output_reg = 123;
    CHECK(Sensor_GetStatus(NULL, &output_reg) == STATUS_NULL_POINTER && output_reg == 123);
    CHECK(Sensor_GetStatus(&s, NULL) == STATUS_NULL_POINTER);
    CHECK(Sensor_ClearFaults(NULL) == STATUS_NULL_POINTER);
    CHECK(Sensor_ResetCounters(NULL) == STATUS_NULL_POINTER);
    CHECK(Flash_Save(NULL, n) == STATUS_NULL_POINTER);
    CHECK(Flash_Save(b, n-1) == STATUS_INVALID_LENGTH);
    CHECK(Flash_Load(NULL, sizeof b, &n) == STATUS_NULL_POINTER);
    CHECK(Flash_Load(b, sizeof b, NULL) == STATUS_NULL_POINTER);
    CHECK(Flash_Load(bad, sizeof bad - 1, &n) == STATUS_BUFFER_TOO_SMALL);
    CHECK(n == FRAME_SIZE && memcmp(bad, b, sizeof b) == 0);
    CHECK(UART_Send(NULL, n) == STATUS_NULL_POINTER);
    CHECK(UART_Send(b, n-1) == STATUS_INVALID_LENGTH);
    puts("All included verification checks: PASSED");
}
int main(void)
{
    Sensor_t sensors[SENSOR_COUNT];
    uint8_t frame[FRAME_SIZE] = {0}, loaded[FRAME_SIZE] = {0};
    size_t n = 0, loaded_n = 0;
    CHECK(Flash_Load(loaded, sizeof loaded, &loaded_n) == STATUS_NOT_READY && loaded_n == 0);
    puts("--- Industrial Sensor Management System ---");
    for (size_t i = 0; i < SENSOR_COUNT; ++i) {
        OK(Sensor_Init(&sensors[i], &configs[i]));
        OK(Sensor_SetCommunication(&sensors[i], true));
        OK(Sensor_UpdateMeasurement(&sensors[i], configs[i].type, samples[i], 1000));
        CheckRoundTrip(&sensors[i]);
    }
    puts("Sensor Initialization: SUCCESS\n\n--- Initial Measurements ---\nID  Type          Measurement\tMode");
    for (size_t i = 0; i < SENSOR_COUNT; ++i) Sensor_Print(&sensors[i]);
    Sensor_t *s = NULL;
    OK(Sensor_Find(sensors, SENSOR_COUNT, 1, &s)); CHECK(s == &sensors[0]);
    puts("\n--- Sensor Configuration Update ---");
    printf("Selected Sensor ID: %u\nPrevious Interval : %" PRIu32 " ms\n", (unsigned)s->config.sensor_id, s->config.interval_ms);
    OK(Sensor_SetInterval(s, 250));
    printf("Updated Interval  : %" PRIu32 " ms\n", s->config.interval_ms);
    puts("\n--- Fault Simulation ---");
    OK(Sensor_UpdateMeasurement(s, SENSOR_TEMPERATURE, 950, 2000));
    Sensor_Print(s);
    CHECK(s->diagnostic.status_register & STATUS_HIGH_MASK);
    printf("High Fault: ACTIVE\nFault Count: %" PRIu32 "\n", s->diagnostic.fault_count);
    CHECK(Sensor_ClearFaults(s) == STATUS_FAULT_ACTIVE);
    puts("\n--- Fault Recovery ---");
    OK(Sensor_UpdateMeasurement(s, SENSOR_TEMPERATURE, 400, 3000));
    CHECK(s->diagnostic.status_register & STATUS_FAULT_MASK);
    OK(Sensor_ClearFaults(s)); Sensor_Print(s);
    printf("Fault Clear: SUCCESS\nFault Active: NO\nSample Count: %" PRIu32 "\nFault Count: %" PRIu32 "\n", s->diagnostic.sample_count, s->diagnostic.fault_count);
    uint32_t reg; OK(Sensor_GetStatus(s, &reg)); CHECK(reg == UINT32_C(0x61));
    puts("\n--- Telemetry Transmission ---");
    printf("Status Register: 0x%08" PRIX32 "\n", reg);
    OK(Telemetry_Serialize(s, frame, sizeof frame, &n));
    const uint8_t expected[FRAME_SIZE] = {0xAA,1,1,1,0,0,0x0B,0xB8,0,0,1,0x90,0,0,0,0x61,0x62};
    CHECK(n == FRAME_SIZE && memcmp(frame, expected, n) == 0);
    printf("Serialization: SUCCESS\nFrame Size: %zu bytes\n", n);
    OK(UART_Send(frame, n));
    puts("\n--- Flash Storage ---");
    OK(Flash_Save(frame, n)); puts("Flash Save: SUCCESS");
    OK(Flash_Load(loaded, sizeof loaded, &loaded_n)); puts("Flash Load: SUCCESS");
    CHECK(loaded_n == n && memcmp(frame, loaded, n) == 0);
    SensorMeasurement_t received; uint8_t id, status; int32_t value;
    OK(Telemetry_Deserialize(loaded, loaded_n, &received, &id, &status));
    OK(Sensor_ReadMeasurement(&received, &value));
    CHECK(id == 1 && received.type == SENSOR_TEMPERATURE && value == 400 && received.timestamp == 3000 && status == 0x61);
    puts("\n--- Telemetry Reception ---\nDeserialization: SUCCESS");
    printf("Received ID: %u\nReceived Type: TEMPERATURE\nReceived Value: %" PRId32 "\nTimestamp: %" PRIu32 "\n", (unsigned)id, value, received.timestamp);
    puts("\n--- Verification ---"); Test();
    puts("Industrial Sensor Management: COMPLETED");
    return EXIT_SUCCESS;
}
