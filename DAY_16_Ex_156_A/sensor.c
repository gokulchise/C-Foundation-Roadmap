#include "sensor.h"
#include <stdio.h>
#include <inttypes.h>

static uint32_t SetModeBits(uint32_t reg, SensorMode_t mode)
{
    return (reg & ~STATUS_MODE_MASK) | ((uint32_t)mode << STATUS_MODE_POS);
}
static bool ValidType(SensorType_t type)
{
    return type == SENSOR_TEMPERATURE || type == SENSOR_VOLTAGE ||
           type == SENSOR_CURRENT || type == SENSOR_PRESSURE;
}
Status_t Sensor_ValidateValue(SensorType_t type, int32_t value)
{
    int32_t min, max;
    switch (type) {
        case SENSOR_TEMPERATURE: min = -400; max = 1250; break;
        case SENSOR_VOLTAGE: min = 0; max = 5000; break;
        case SENSOR_CURRENT: min = -10000; max = 10000; break;
        case SENSOR_PRESSURE: min = 0; max = 200000; break;
        default: return STATUS_INVALID_TYPE;
    }
    return value < min || value > max ? STATUS_INVALID_VALUE : STATUS_SUCCESS;
}
Status_t Sensor_MakeMeasurement(SensorType_t type, int32_t value,
                                uint32_t timestamp, SensorMeasurement_t *out)
{
    if (!out) return STATUS_NULL_POINTER;
    Status_t rc = Sensor_ValidateValue(type, value);
    if (rc != STATUS_SUCCESS) return rc;
    SensorMeasurement_t temp = {.type = type, .timestamp = timestamp};
    switch (type) {
        case SENSOR_TEMPERATURE: temp.value.temperature_x10 = (int16_t)value; break;
        case SENSOR_VOLTAGE: temp.value.voltage_mv = (uint16_t)value; break;
        case SENSOR_CURRENT: temp.value.current_ma = value; break;
        case SENSOR_PRESSURE: temp.value.pressure_pa = (uint32_t)value; break;
        default: return STATUS_INVALID_TYPE;
    }
    *out = temp;
    return STATUS_SUCCESS;
}
Status_t Sensor_ReadMeasurement(const SensorMeasurement_t *m, int32_t *value)
{
    if (!m || !value) return STATUS_NULL_POINTER;
    int32_t v;
    switch (m->type) {
        case SENSOR_NONE: return STATUS_NOT_READY;
        case SENSOR_TEMPERATURE: v = m->value.temperature_x10; break;
        case SENSOR_VOLTAGE: v = m->value.voltage_mv; break;
        case SENSOR_CURRENT: v = m->value.current_ma; break;
        case SENSOR_PRESSURE:
            if (m->value.pressure_pa > UINT32_C(200000)) return STATUS_INVALID_VALUE;
            v = (int32_t)m->value.pressure_pa; break;
        default: return STATUS_INVALID_TYPE;
    }
    Status_t rc = Sensor_ValidateValue(m->type, v);
    if (rc != STATUS_SUCCESS) return rc;
    *value = v;
    return STATUS_SUCCESS;
}
Status_t Sensor_ValidateConfig(const SensorConfig_t *c)
{
    if (!c) return STATUS_NULL_POINTER;
    if (!c->sensor_id) return STATUS_INVALID_ID;
    if (!ValidType(c->type)) return STATUS_INVALID_TYPE;
    if (c->interval_ms < MIN_INTERVAL_MS || c->interval_ms > MAX_INTERVAL_MS ||
        c->lower_limit > c->upper_limit ||
        Sensor_ValidateValue(c->type, c->lower_limit) != STATUS_SUCCESS ||
        Sensor_ValidateValue(c->type, c->upper_limit) != STATUS_SUCCESS)
        return STATUS_INVALID_CONFIG;
    return STATUS_SUCCESS;
}
static Status_t ValidateSensor(const Sensor_t *s)
{
    return s ? Sensor_ValidateConfig(&s->config) : STATUS_NULL_POINTER;
}
Status_t Sensor_Init(Sensor_t *s, const SensorConfig_t *c)
{
    if (!s || !c) return STATUS_NULL_POINTER;
    Status_t rc = Sensor_ValidateConfig(c);
    if (rc != STATUS_SUCCESS) return rc;
    Sensor_t temp = {.config = *c};
    if (c->enabled) temp.diagnostic.status_register = STATUS_ENABLE_MASK;
    *s = temp;
    return STATUS_SUCCESS;
}
Status_t Sensor_Find(Sensor_t *s, size_t count, uint8_t id, Sensor_t **result)
{
    if (!s || !result) return STATUS_NULL_POINTER;
    if (!id) return STATUS_INVALID_ID;
    Sensor_t *found = NULL;
    for (size_t i = 0; i < count; ++i) {
        if (s[i].config.sensor_id == id) {
            if (found) return STATUS_DUPLICATE_ID;
            found = &s[i];
        }
    }
    if (!found) return STATUS_SENSOR_NOT_FOUND;
    Status_t rc = ValidateSensor(found);
    if (rc != STATUS_SUCCESS) return rc;
    *result = found;
    return STATUS_SUCCESS;
}
Status_t Sensor_SetEnabled(Sensor_t *s, bool enabled)
{
    Status_t rc = ValidateSensor(s);
    if (rc != STATUS_SUCCESS) return rc;
    uint32_t reg = s->diagnostic.status_register;
    if (enabled) reg |= STATUS_ENABLE_MASK;
    else {
        reg &= ~STATUS_ENABLE_MASK;
        if (!(reg & STATUS_FAULT_MASK)) reg = SetModeBits(reg, MODE_IDLE);
    }
    s->config.enabled = enabled;
    s->diagnostic.status_register = reg;
    return STATUS_SUCCESS;
}
Status_t Sensor_SetInterval(Sensor_t *s, uint32_t interval_ms)
{
    Status_t rc = ValidateSensor(s);
    if (rc != STATUS_SUCCESS) return rc;
    SensorConfig_t temp = s->config;
    temp.interval_ms = interval_ms;
    rc = Sensor_ValidateConfig(&temp);
    if (rc != STATUS_SUCCESS) return rc;
    s->config = temp;
    return STATUS_SUCCESS;
}
Status_t Sensor_UpdateMeasurement(Sensor_t *s, SensorType_t type,
                                  int32_t value, uint32_t timestamp)
{
    Status_t rc = ValidateSensor(s);
    if (rc != STATUS_SUCCESS) return rc;
    if (!ValidType(type)) return STATUS_INVALID_TYPE;
    if (type != s->config.type) return STATUS_TYPE_MISMATCH;
    if (!s->config.enabled) return STATUS_SENSOR_DISABLED;
    SensorMeasurement_t next;
    rc = Sensor_MakeMeasurement(type, value, timestamp, &next);
    if (rc != STATUS_SUCCESS) return rc;
    uint32_t faults = 0U;
    if (value < s->config.lower_limit) faults |= STATUS_LOW_MASK;
    if (value > s->config.upper_limit) faults |= STATUS_HIGH_MASK;
    SensorDiagnostic_t d = s->diagnostic;
    bool new_episode = faults != 0U && !(d.status_register & STATUS_FAULT_MASK);
    if (d.sample_count == UINT32_MAX || (new_episode && d.fault_count == UINT32_MAX))
        return STATUS_COUNTER_OVERFLOW;
    ++d.sample_count;
    if (new_episode) ++d.fault_count;
    d.status_register |= STATUS_READY_MASK | faults;
    if (faults) d.status_register |= STATUS_FAULT_MASK;
    d.status_register = SetModeBits(d.status_register,
        (d.status_register & STATUS_FAULT_MASK) ? MODE_FAULT : MODE_RUNNING);
    s->measurement = next;
    s->diagnostic = d;
    return STATUS_SUCCESS;
}
Status_t Sensor_GetMeasurement(const Sensor_t *s, int32_t *value)
{
    if (!s || !value) return STATUS_NULL_POINTER;
    Status_t rc = ValidateSensor(s);
    if (rc != STATUS_SUCCESS) return rc;
    if (!(s->diagnostic.status_register & STATUS_READY_MASK)) return STATUS_NOT_READY;
    if (s->measurement.type != s->config.type) return STATUS_TYPE_MISMATCH;
    return Sensor_ReadMeasurement(&s->measurement, value);
}
Status_t Sensor_ClearMeasurement(Sensor_t *s)
{
    Status_t rc = ValidateSensor(s);
    if (rc != STATUS_SUCCESS) return rc;
    s->measurement = (SensorMeasurement_t){0};
    uint32_t reg = s->diagnostic.status_register & ~STATUS_READY_MASK;
    s->diagnostic.status_register = SetModeBits(reg,
        (reg & STATUS_FAULT_MASK) ? MODE_FAULT : MODE_IDLE);
    return STATUS_SUCCESS;
}
Status_t Sensor_SetMode(Sensor_t *s, SensorMode_t mode)
{
    Status_t rc = ValidateSensor(s);
    if (rc != STATUS_SUCCESS) return rc;
    if (mode != MODE_IDLE && mode != MODE_RUNNING && mode != MODE_STANDBY && mode != MODE_FAULT)
        return STATUS_INVALID_MODE;
    uint32_t reg = s->diagnostic.status_register;
    if ((reg & STATUS_FAULT_MASK) && mode != MODE_FAULT) return STATUS_FAULT_ACTIVE;
    if (!(reg & STATUS_FAULT_MASK) && mode == MODE_FAULT) return STATUS_INVALID_MODE;
    if (!s->config.enabled && (mode == MODE_RUNNING || mode == MODE_STANDBY))
        return STATUS_SENSOR_DISABLED;
    s->diagnostic.status_register = SetModeBits(reg, mode);
    return STATUS_SUCCESS;
}
Status_t Sensor_SetCommunication(Sensor_t *s, bool ok)
{
    Status_t rc = ValidateSensor(s);
    if (rc != STATUS_SUCCESS) return rc;
    if (ok) s->diagnostic.status_register |= STATUS_COMM_MASK;
    else s->diagnostic.status_register &= ~STATUS_COMM_MASK;
    return STATUS_SUCCESS;
}
Status_t Sensor_GetStatus(const Sensor_t *s, uint32_t *status)
{
    if (!s || !status) return STATUS_NULL_POINTER;
    Status_t rc = ValidateSensor(s);
    if (rc != STATUS_SUCCESS) return rc;
    *status = s->diagnostic.status_register;
    return STATUS_SUCCESS;
}
Status_t Sensor_ClearFaults(Sensor_t *s)
{
    Status_t rc = ValidateSensor(s);
    if (rc != STATUS_SUCCESS) return rc;
    uint32_t reg = s->diagnostic.status_register;
    if (!(reg & STATUS_FAULT_MASK)) return STATUS_SUCCESS;
    if (!s->config.enabled) return STATUS_SENSOR_DISABLED;
    int32_t value;
    rc = Sensor_GetMeasurement(s, &value);
    if (rc != STATUS_SUCCESS) return rc;
    if (value < s->config.lower_limit || value > s->config.upper_limit) return STATUS_FAULT_ACTIVE;
    s->diagnostic.status_register = SetModeBits(reg & ~(STATUS_LIMIT_MASK | STATUS_FAULT_MASK), MODE_IDLE);
    return STATUS_SUCCESS;
}
Status_t Sensor_ResetCounters(Sensor_t *s)
{
    Status_t rc = ValidateSensor(s);
    if (rc != STATUS_SUCCESS) return rc;
    s->diagnostic.sample_count = 0U;
    s->diagnostic.fault_count = 0U;
    return STATUS_SUCCESS;
}
void Sensor_Print(const Sensor_t *s)
{
    if (ValidateSensor(s) != STATUS_SUCCESS) return;
    static const char *const modes[] = {"IDLE", "RUNNING", "STANDBY", "FAULT"};
    printf("%u   ", (unsigned)s->config.sensor_id);
    int32_t value;
    if (Sensor_GetMeasurement(s, &value) != STATUS_SUCCESS) printf("%-26s", "Not ready");
    else switch (s->measurement.type) {
        case SENSOR_TEMPERATURE: {
            int32_t magnitude = value < 0 ? -value : value;
            printf("Temperature   %s%" PRId32 ".%" PRId32 " C\t", value < 0 ? "-" : "", magnitude/10, magnitude%10); break;
        }
        case SENSOR_VOLTAGE: printf("Voltage       %" PRId32 " mV\t", value); break;
        case SENSOR_CURRENT: printf("Current       %" PRId32 " mA\t", value); break;
        case SENSOR_PRESSURE: printf("Pressure      %" PRId32 " Pa\t", value); break;
        default: return;
    }
    puts(modes[(s->diagnostic.status_register & STATUS_MODE_MASK) >> STATUS_MODE_POS]);
}
