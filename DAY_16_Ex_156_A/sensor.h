#ifndef SENSOR_H
#define SENSOR_H
#include "common.h"
#include "config.h"
typedef enum {
    SENSOR_NONE, SENSOR_TEMPERATURE, SENSOR_VOLTAGE,
    SENSOR_CURRENT, SENSOR_PRESSURE
} SensorType_t;
typedef enum { MODE_IDLE, MODE_RUNNING, MODE_STANDBY, MODE_FAULT } SensorMode_t;
typedef struct {
    uint8_t sensor_id;
    SensorType_t type;
    uint32_t interval_ms;
    int32_t lower_limit, upper_limit;
    bool enabled;
} SensorConfig_t;
typedef union {
    int16_t temperature_x10;
    uint16_t voltage_mv;
    int32_t current_ma;
    uint32_t pressure_pa;
} SensorValue_t;
typedef struct {
    SensorType_t type;
    SensorValue_t value;
    uint32_t timestamp;
} SensorMeasurement_t;
typedef struct {
    uint32_t status_register, sample_count, fault_count;
} SensorDiagnostic_t;
typedef struct {
    SensorConfig_t config;
    SensorMeasurement_t measurement;
    SensorDiagnostic_t diagnostic;
} Sensor_t;
Status_t Sensor_ValidateConfig(const SensorConfig_t *config);
Status_t Sensor_Init(Sensor_t *sensor, const SensorConfig_t *config);
Status_t Sensor_Find(Sensor_t *sensors, size_t count, uint8_t sensor_id, Sensor_t **result);
Status_t Sensor_SetEnabled(Sensor_t *sensor, bool enabled);
Status_t Sensor_SetInterval(Sensor_t *sensor, uint32_t interval_ms);
Status_t Sensor_UpdateMeasurement(Sensor_t *sensor, SensorType_t type, int32_t value, uint32_t timestamp);
Status_t Sensor_GetMeasurement(const Sensor_t *sensor, int32_t *value);
Status_t Sensor_ClearMeasurement(Sensor_t *sensor);
Status_t Sensor_SetMode(Sensor_t *sensor, SensorMode_t mode);
Status_t Sensor_SetCommunication(Sensor_t *sensor, bool communication_ok);
Status_t Sensor_GetStatus(const Sensor_t *sensor, uint32_t *status);
Status_t Sensor_ClearFaults(Sensor_t *sensor);
Status_t Sensor_ResetCounters(Sensor_t *sensor);
void Sensor_Print(const Sensor_t *sensor);
/* Shared typed-payload helpers for the telemetry module. */
Status_t Sensor_ValidateValue(SensorType_t type, int32_t value);
Status_t Sensor_MakeMeasurement(SensorType_t type, int32_t value, uint32_t timestamp, SensorMeasurement_t *out);
Status_t Sensor_ReadMeasurement(const SensorMeasurement_t *measurement, int32_t *value);
#endif
