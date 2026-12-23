#include "telemetry.h"
#include <limits.h>
#include <string.h>
_Static_assert(CHAR_BIT == 8, "Telemetry requires 8-bit bytes");
_Static_assert(FRAME_SIZE == 17U, "Unexpected protocol frame size");
static uint8_t Checksum(const uint8_t *b)
{
    uint32_t sum = 0U;
    for (size_t i = 0; i < FRAME_SIZE - 1U; ++i) sum += b[i];
    return (uint8_t)(sum & UINT32_C(0xFF));
}
static void Put32(uint8_t *b, uint32_t v)
{
    b[0] = (uint8_t)(v >> 24U);
    b[1] = (uint8_t)(v >> 16U);
    b[2] = (uint8_t)(v >> 8U);
    b[3] = (uint8_t)v;
}
static uint32_t Get32(const uint8_t *b)
{
    return ((uint32_t)b[0] << 24U) | ((uint32_t)b[1] << 16U) |
           ((uint32_t)b[2] << 8U) | (uint32_t)b[3];
}
/* Convert two's-complement wire bits without out-of-range signed casts. */
static int32_t DecodeSigned(uint32_t bits)
{
    if (bits <= (uint32_t)INT32_MAX) return (int32_t)bits;
    return -1 - (int32_t)(UINT32_MAX - bits);
}
static bool ValidStatus(uint32_t reg)
{
    bool fault = (reg & STATUS_FAULT_MASK) != 0U;
    bool limits = (reg & STATUS_LIMIT_MASK) != 0U;
    uint32_t mode = (reg & STATUS_MODE_MASK) >> STATUS_MODE_POS;
    return (reg & STATUS_READY_MASK) != 0U && fault == limits &&
           fault == (mode == MODE_FAULT) &&
           ((reg & STATUS_ENABLE_MASK) || mode == MODE_IDLE || mode == MODE_FAULT);
}
Status_t Telemetry_Serialize(const Sensor_t *s, uint8_t *buffer, size_t capacity, size_t *written)
{
    if (!s || !buffer || !written) return STATUS_NULL_POINTER;
    if (capacity < FRAME_SIZE) return STATUS_BUFFER_TOO_SMALL;
    int32_t value;
    Status_t rc = Sensor_GetMeasurement(s, &value);
    if (rc != STATUS_SUCCESS) return rc;
    uint32_t reg = s->diagnostic.status_register;
    if (!ValidStatus(reg) || ((reg & STATUS_ENABLE_MASK) != 0U) != s->config.enabled)
        return STATUS_INVALID_FRAME;
    /* A current limit violation must be reflected in its latched flag. */
    if ((value < s->config.lower_limit && !(reg & STATUS_LOW_MASK)) ||
        (value > s->config.upper_limit && !(reg & STATUS_HIGH_MASK)))
        return STATUS_INVALID_FRAME;
    uint8_t frame[FRAME_SIZE] = {FRAME_HEADER, FRAME_VERSION, s->config.sensor_id,
                                (uint8_t)s->measurement.type};
    Put32(&frame[4], s->measurement.timestamp);
    Put32(&frame[8], (uint32_t)value); /* Defined modulo 2^32 for negative values. */
    frame[15] = (uint8_t)reg;
    frame[16] = Checksum(frame);
    memcpy(buffer, frame, FRAME_SIZE); /* Copy encoded bytes, not a C structure. */
    *written = FRAME_SIZE;
    return STATUS_SUCCESS;
}
Status_t Telemetry_Deserialize(const uint8_t *buffer, size_t length, SensorMeasurement_t *m,
                               uint8_t *sensor_id, uint8_t *status)
{
    if (!buffer || !m || !sensor_id || !status) return STATUS_NULL_POINTER;
    if (length != FRAME_SIZE) return STATUS_INVALID_LENGTH;
    if (buffer[0] != FRAME_HEADER) return STATUS_INVALID_HEADER;
    if (buffer[1] != FRAME_VERSION) return STATUS_INVALID_VERSION;
    if (Checksum(buffer) != buffer[16]) return STATUS_CHECKSUM_ERROR;
    if (!buffer[2]) return STATUS_INVALID_ID;
    if (buffer[3] < SENSOR_TEMPERATURE || buffer[3] > SENSOR_PRESSURE) return STATUS_INVALID_TYPE;
    if (buffer[12] || buffer[13] || buffer[14] || !ValidStatus(buffer[15])) return STATUS_INVALID_FRAME;
    SensorType_t type = (SensorType_t)buffer[3];
    uint32_t raw = Get32(&buffer[8]);
    /* Unsigned variants cannot carry negative values. */
    if ((type == SENSOR_VOLTAGE || type == SENSOR_PRESSURE) && raw > (uint32_t)INT32_MAX)
        return STATUS_INVALID_VALUE;
    SensorMeasurement_t temp;
    Status_t rc = Sensor_MakeMeasurement(type, DecodeSigned(raw), Get32(&buffer[4]), &temp);
    if (rc != STATUS_SUCCESS) return rc;
    *m = temp;
    *sensor_id = buffer[2];
    *status = buffer[15];
    return STATUS_SUCCESS;
}
