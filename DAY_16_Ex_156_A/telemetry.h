#ifndef TELEMETRY_H
#define TELEMETRY_H
#include "sensor.h"
Status_t Telemetry_Serialize(const Sensor_t *sensor, uint8_t *buffer, size_t capacity, size_t *written);
Status_t Telemetry_Deserialize(const uint8_t *buffer, size_t length, SensorMeasurement_t *measurement, uint8_t *sensor_id, uint8_t *status);
#endif
