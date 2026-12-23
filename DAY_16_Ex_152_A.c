/*

Exercise 152: 
	Tagged Unions and Variant Data Handling
Difficulty: 
	Advanced
Concepts: 
	Tagged unions, enumerations, active member tracking, variant data, type-safe interfaces and defensive programming.

1. Objective
	Develop a multi-type sensor data management system using tagged unions to safely store, retrieve and process different sensor measurement types within a common structure.


*/

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <inttypes.h>
#include <stdlib.h>

#define SENSOR_COUNT 4U

typedef enum {
    SENSOR_NONE,
    SENSOR_TEMPERATURE,
    SENSOR_VOLTAGE,
    SENSOR_CURRENT,
    SENSOR_PRESSURE
} SensorType_t;

typedef union {
    int16_t  temperature_x10;
    uint16_t voltage_mv;
    int32_t  current_ma;
    uint32_t pressure_pa;
} SensorValue_t;

typedef struct {
    uint8_t sensor_id;
    SensorType_t type;
    SensorValue_t value;
} SensorData_t;

typedef enum {
    STATUS_SUCCESS,
    STATUS_NULL_POINTER,
    STATUS_INVALID_ID,
    STATUS_INVALID_VALUE,
    STATUS_INVALID_TYPE,
    STATUS_TYPE_MISMATCH,
    STATUS_NOT_READY
} Status_t;

/* Validate the record without accessing its payload. */
static Status_t Sensor_Validate(const SensorData_t *sensor)
{
    if (sensor == NULL)
        return STATUS_NULL_POINTER;
    if (sensor->sensor_id == 0U)
        return STATUS_INVALID_ID;

    switch (sensor->type) {
        case SENSOR_NONE:
        case SENSOR_TEMPERATURE:
        case SENSOR_VOLTAGE:
        case SENSOR_CURRENT:
        case SENSOR_PRESSURE:
            return STATUS_SUCCESS;
        default:
            return STATUS_INVALID_TYPE;
    }
}

/* Check the tag before accessing a union member. */
static Status_t Sensor_CheckType(const SensorData_t *sensor,
                                 SensorType_t expected)
{
    Status_t status = Sensor_Validate(sensor);
    if (status != STATUS_SUCCESS)
        return status;
    if (sensor->type == SENSOR_NONE)
        return STATUS_NOT_READY;
    if (sensor->type != expected)
        return STATUS_TYPE_MISMATCH;
    return STATUS_SUCCESS;
}

Status_t Sensor_Init(SensorData_t *sensor, uint8_t sensor_id)
{
    if (sensor == NULL)
        return STATUS_NULL_POINTER;
    if (sensor_id == 0U)
        return STATUS_INVALID_ID;

    *sensor = (SensorData_t){.sensor_id = sensor_id,
                             .type = SENSOR_NONE,
                             .value = {0}};
    return STATUS_SUCCESS;
}

Status_t Sensor_SetTemperature(SensorData_t *sensor,
                               int16_t temperature_x10)
{
    Status_t status = Sensor_Validate(sensor);
    if (status != STATUS_SUCCESS)
        return status;
    if (temperature_x10 < -400 || temperature_x10 > 1250)
        return STATUS_INVALID_VALUE;

    sensor->value.temperature_x10 = temperature_x10;
    sensor->type = SENSOR_TEMPERATURE;
    return STATUS_SUCCESS;
}

Status_t Sensor_SetVoltage(SensorData_t *sensor, uint16_t voltage_mv)
{
    Status_t status = Sensor_Validate(sensor);
    if (status != STATUS_SUCCESS)
        return status;
    if (voltage_mv > 5000U)
        return STATUS_INVALID_VALUE;

    sensor->value.voltage_mv = voltage_mv;
    sensor->type = SENSOR_VOLTAGE;
    return STATUS_SUCCESS;
}

Status_t Sensor_SetCurrent(SensorData_t *sensor, int32_t current_ma)
{
    Status_t status = Sensor_Validate(sensor);
    if (status != STATUS_SUCCESS)
        return status;
    if (current_ma < -10000 || current_ma > 10000)
        return STATUS_INVALID_VALUE;

    sensor->value.current_ma = current_ma;
    sensor->type = SENSOR_CURRENT;
    return STATUS_SUCCESS;
}

Status_t Sensor_SetPressure(SensorData_t *sensor, uint32_t pressure_pa)
{
    Status_t status = Sensor_Validate(sensor);
    if (status != STATUS_SUCCESS)
        return status;
    if (pressure_pa > 200000U)
        return STATUS_INVALID_VALUE;

    sensor->value.pressure_pa = pressure_pa;
    sensor->type = SENSOR_PRESSURE;
    return STATUS_SUCCESS;
}

Status_t Sensor_GetTemperature(const SensorData_t *sensor,
                               int16_t *temperature_x10)
{
    if (temperature_x10 == NULL)
        return STATUS_NULL_POINTER;
    Status_t status = Sensor_CheckType(sensor, SENSOR_TEMPERATURE);
    if (status != STATUS_SUCCESS)
        return status;
    int16_t v = sensor->value.temperature_x10;
    if (v < -400 || v > 1250)
        return STATUS_INVALID_VALUE;
    *temperature_x10 = v;
    return STATUS_SUCCESS;
}

Status_t Sensor_GetVoltage(const SensorData_t *sensor, uint16_t *voltage_mv)
{
    if (voltage_mv == NULL)
        return STATUS_NULL_POINTER;
    Status_t status = Sensor_CheckType(sensor, SENSOR_VOLTAGE);
    if (status != STATUS_SUCCESS)
        return status;
    uint16_t v = sensor->value.voltage_mv;
    if (v > 5000U)
        return STATUS_INVALID_VALUE;
    *voltage_mv = v;
    return STATUS_SUCCESS;
}

Status_t Sensor_GetCurrent(const SensorData_t *sensor, int32_t *current_ma)
{
    if (current_ma == NULL)
        return STATUS_NULL_POINTER;
    Status_t status = Sensor_CheckType(sensor, SENSOR_CURRENT);
    if (status != STATUS_SUCCESS)
        return status;
    int32_t v = sensor->value.current_ma;
    if (v < -10000 || v > 10000)
        return STATUS_INVALID_VALUE;
    *current_ma = v;
    return STATUS_SUCCESS;
}

Status_t Sensor_GetPressure(const SensorData_t *sensor, uint32_t *pressure_pa)
{
    if (pressure_pa == NULL)
        return STATUS_NULL_POINTER;
    Status_t status = Sensor_CheckType(sensor, SENSOR_PRESSURE);
    if (status != STATUS_SUCCESS)
        return status;
    uint32_t v = sensor->value.pressure_pa;
    if (v > 200000U)
        return STATUS_INVALID_VALUE;
    *pressure_pa = v;
    return STATUS_SUCCESS;
}

Status_t Sensor_Clear(SensorData_t *sensor)
{
    Status_t status = Sensor_Validate(sensor);
    if (status != STATUS_SUCCESS)
        return status;
    sensor->value = (SensorValue_t){0};
    sensor->type = SENSOR_NONE;
    return STATUS_SUCCESS;
}

/* Display signed tenths correctly, including -0.5 C. */
static void PrintTemperature(int16_t value)
{
    int32_t magnitude = value;
    if (magnitude < 0) {
        putchar('-');
        magnitude = -magnitude;
    }
    printf("%" PRId32 ".%" PRId32 " C\n",
           magnitude / 10, magnitude % 10);
}

Status_t Sensor_Print(const SensorData_t *sensor)
{
    Status_t status = Sensor_Validate(sensor);
    if (status != STATUS_SUCCESS)
        return status;

    switch (sensor->type) {
        case SENSOR_TEMPERATURE: {
            int16_t v;
            status = Sensor_GetTemperature(sensor, &v);
            if (status != STATUS_SUCCESS) return status;
            printf("Sensor %u - Temperature : ", (unsigned)sensor->sensor_id);
            PrintTemperature(v);
            break;
        }
        case SENSOR_VOLTAGE: {
            uint16_t v;
            status = Sensor_GetVoltage(sensor, &v);
            if (status != STATUS_SUCCESS) return status;
            printf("Sensor %u - Voltage     : %u mV\n",
                   (unsigned)sensor->sensor_id, (unsigned)v);
            break;
        }
        case SENSOR_CURRENT: {
            int32_t v;
            status = Sensor_GetCurrent(sensor, &v);
            if (status != STATUS_SUCCESS) return status;
            printf("Sensor %u - Current     : %" PRId32 " mA\n",
                   (unsigned)sensor->sensor_id, v);
            break;
        }
        case SENSOR_PRESSURE: {
            uint32_t v;
            status = Sensor_GetPressure(sensor, &v);
            if (status != STATUS_SUCCESS) return status;
            printf("Sensor %u - Pressure    : %" PRIu32 " Pa\n",
                   (unsigned)sensor->sensor_id, v);
            break;
        }
        case SENSOR_NONE:
            return STATUS_NOT_READY;
        default:
            return STATUS_INVALID_TYPE;
    }
    return STATUS_SUCCESS;
}

#define CHECK(c) do { \
    if (!(c)) { \
        fprintf(stderr, "Test failed at line %d: %s\n", __LINE__, #c); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

static void Sensor_Test(void)
{
    SensorData_t s = {0};
    int16_t t = 99;
    uint16_t v = 99U;
    int32_t c = 99;
    uint32_t p = 99U;

    CHECK(Sensor_Init(&s, 255U) == STATUS_SUCCESS);
    CHECK(Sensor_GetTemperature(&s, &t) == STATUS_NOT_READY && t == 99);
    CHECK(Sensor_GetVoltage(&s, &v) == STATUS_NOT_READY && v == 99U);
    CHECK(Sensor_GetCurrent(&s, &c) == STATUS_NOT_READY && c == 99);
    CHECK(Sensor_GetPressure(&s, &p) == STATUS_NOT_READY && p == 99U);
    CHECK(Sensor_Print(&s) == STATUS_NOT_READY);

    CHECK(Sensor_SetTemperature(&s, -400) == STATUS_SUCCESS);
    CHECK(Sensor_GetTemperature(&s, &t) == STATUS_SUCCESS && t == -400);
    CHECK(Sensor_SetTemperature(&s, 1250) == STATUS_SUCCESS);
    CHECK(Sensor_SetTemperature(&s, 1251) == STATUS_INVALID_VALUE);
    CHECK(Sensor_SetTemperature(&s, -401) == STATUS_INVALID_VALUE);
    CHECK(Sensor_GetTemperature(&s, &t) == STATUS_SUCCESS && t == 1250);
    CHECK(Sensor_GetVoltage(&s, &v) == STATUS_TYPE_MISMATCH && v == 99U);
    CHECK(Sensor_GetCurrent(&s, &c) == STATUS_TYPE_MISMATCH && c == 99);
    CHECK(Sensor_GetPressure(&s, &p) == STATUS_TYPE_MISMATCH && p == 99U);

    CHECK(Sensor_SetVoltage(&s, 0U) == STATUS_SUCCESS);
    CHECK(Sensor_GetVoltage(&s, &v) == STATUS_SUCCESS && v == 0U);
    CHECK(Sensor_SetVoltage(&s, 5000U) == STATUS_SUCCESS);
    CHECK(Sensor_SetVoltage(&s, 5001U) == STATUS_INVALID_VALUE);
    CHECK(Sensor_GetVoltage(&s, &v) == STATUS_SUCCESS && v == 5000U);
    CHECK(Sensor_GetTemperature(&s, &t) == STATUS_TYPE_MISMATCH && t == 1250);

    CHECK(Sensor_SetCurrent(&s, -10000) == STATUS_SUCCESS);
    CHECK(Sensor_GetCurrent(&s, &c) == STATUS_SUCCESS && c == -10000);
    CHECK(Sensor_SetCurrent(&s, 10000) == STATUS_SUCCESS);
    CHECK(Sensor_SetCurrent(&s, 10001) == STATUS_INVALID_VALUE);
    CHECK(Sensor_SetCurrent(&s, -10001) == STATUS_INVALID_VALUE);
    CHECK(Sensor_GetCurrent(&s, &c) == STATUS_SUCCESS && c == 10000);

    CHECK(Sensor_SetPressure(&s, 0U) == STATUS_SUCCESS);
    CHECK(Sensor_GetPressure(&s, &p) == STATUS_SUCCESS && p == 0U);
    CHECK(Sensor_SetPressure(&s, 200000U) == STATUS_SUCCESS);
    CHECK(Sensor_SetPressure(&s, 200001U) == STATUS_INVALID_VALUE);
    CHECK(Sensor_GetPressure(&s, &p) == STATUS_SUCCESS && p == 200000U);
    CHECK(Sensor_Init(&s, 0U) == STATUS_INVALID_ID);
    CHECK(s.sensor_id == 255U && s.type == SENSOR_PRESSURE);
    CHECK(s.value.pressure_pa == 200000U);

    CHECK(Sensor_Init(NULL, 1U) == STATUS_NULL_POINTER);
    CHECK(Sensor_SetTemperature(NULL, 0) == STATUS_NULL_POINTER);
    CHECK(Sensor_SetVoltage(NULL, 0U) == STATUS_NULL_POINTER);
    CHECK(Sensor_SetCurrent(NULL, 0) == STATUS_NULL_POINTER);
    CHECK(Sensor_SetPressure(NULL, 0U) == STATUS_NULL_POINTER);
    CHECK(Sensor_GetTemperature(NULL, &t) == STATUS_NULL_POINTER);
    CHECK(Sensor_GetVoltage(NULL, &v) == STATUS_NULL_POINTER);
    CHECK(Sensor_GetCurrent(NULL, &c) == STATUS_NULL_POINTER);
    CHECK(Sensor_GetPressure(NULL, &p) == STATUS_NULL_POINTER);
    CHECK(Sensor_GetTemperature(&s, NULL) == STATUS_NULL_POINTER);
    CHECK(Sensor_GetVoltage(&s, NULL) == STATUS_NULL_POINTER);
    CHECK(Sensor_GetCurrent(&s, NULL) == STATUS_NULL_POINTER);
    CHECK(Sensor_GetPressure(&s, NULL) == STATUS_NULL_POINTER);
    CHECK(Sensor_Clear(NULL) == STATUS_NULL_POINTER);
    CHECK(Sensor_Print(NULL) == STATUS_NULL_POINTER);
    CHECK(t == 1250 && v == 5000U && c == 10000 && p == 200000U);

    s.type = (SensorType_t)99;
    CHECK(Sensor_GetPressure(&s, &p) == STATUS_INVALID_TYPE && p == 200000U);
    CHECK(Sensor_SetVoltage(&s, 100U) == STATUS_INVALID_TYPE);
    CHECK(Sensor_Clear(&s) == STATUS_INVALID_TYPE);
    CHECK(Sensor_Print(&s) == STATUS_INVALID_TYPE);
    CHECK(s.type == (SensorType_t)99 && s.value.pressure_pa == 200000U);

    CHECK(Sensor_Init(&s, 1U) == STATUS_SUCCESS);
    CHECK(Sensor_SetVoltage(&s, 3300U) == STATUS_SUCCESS);
    s.value.voltage_mv = 6000U; /* Deliberately invalid payload */
    CHECK(Sensor_GetVoltage(&s, &v) == STATUS_INVALID_VALUE && v == 5000U);
    CHECK(Sensor_Print(&s) == STATUS_INVALID_VALUE);
    s.sensor_id = 0U;
    CHECK(Sensor_SetCurrent(&s, 0) == STATUS_INVALID_ID);
    CHECK(Sensor_GetVoltage(&s, &v) == STATUS_INVALID_ID);

    CHECK(Sensor_Init(&s, 255U) == STATUS_SUCCESS);
    CHECK(Sensor_SetCurrent(&s, -1) == STATUS_SUCCESS);
    CHECK(Sensor_Clear(&s) == STATUS_SUCCESS);
    CHECK(s.sensor_id == 255U && s.type == SENSOR_NONE);
    CHECK(Sensor_GetCurrent(&s, &c) == STATUS_NOT_READY && c == 10000);
}

int main(void)
{
    SensorData_t sensors[SENSOR_COUNT] = {0};
    int16_t temperature = 0;
    uint16_t voltage = 0U;

    puts("--- Tagged Unions and Variant Data Handling ---\n");
    for (size_t i = 0U; i < SENSOR_COUNT; ++i)
        CHECK(Sensor_Init(&sensors[i], (uint8_t)(i + 1U)) == STATUS_SUCCESS);
    puts("Sensor Initialization: SUCCESS");

    CHECK(Sensor_SetTemperature(&sensors[0], 365) == STATUS_SUCCESS);
    CHECK(Sensor_SetVoltage(&sensors[1], 3300U) == STATUS_SUCCESS);
    CHECK(Sensor_SetCurrent(&sensors[2], -1500) == STATUS_SUCCESS);
    CHECK(Sensor_SetPressure(&sensors[3], 101325U) == STATUS_SUCCESS);

    puts("\n--- Sensor Measurements ---\n");
    for (size_t i = 0U; i < SENSOR_COUNT; ++i)
        CHECK(Sensor_Print(&sensors[i]) == STATUS_SUCCESS);

    puts("\n--- Type-Safe Data Access ---\n");
    CHECK(Sensor_GetTemperature(&sensors[0], &temperature) == STATUS_SUCCESS);
    CHECK(temperature == 365);
    printf("Temperature: ");
    PrintTemperature(temperature);
    CHECK(Sensor_GetVoltage(&sensors[0], &voltage) == STATUS_TYPE_MISMATCH);
    CHECK(voltage == 0U);
    puts("Read Sensor 1 Voltage: TYPE_MISMATCH");

    puts("\n--- Variant Type Update ---\n");
    CHECK(Sensor_SetVoltage(&sensors[0], 2500U) == STATUS_SUCCESS);
    CHECK(Sensor_Print(&sensors[0]) == STATUS_SUCCESS);
    CHECK(Sensor_GetTemperature(&sensors[0], &temperature) == STATUS_TYPE_MISMATCH);
    CHECK(temperature == 365);
    puts("Read Previous Temperature: TYPE_MISMATCH");

    puts("\n--- Sensor Clear ---\n");
    CHECK(Sensor_Clear(&sensors[0]) == STATUS_SUCCESS);
    CHECK(sensors[0].sensor_id == 1U && sensors[0].type == SENSOR_NONE);
    printf("Sensor 1 ID: %u\n", (unsigned)sensors[0].sensor_id);
    puts("Sensor 1 Type: NONE");
    CHECK(Sensor_GetVoltage(&sensors[0], &voltage) == STATUS_NOT_READY);
    puts("Read Sensor 1 Voltage: NOT_READY");

    Sensor_Test();
    puts("\nAll tagged union checks: PASSED");
    puts("Tagged Union Status: COMPLETED");
    return EXIT_SUCCESS;
}
