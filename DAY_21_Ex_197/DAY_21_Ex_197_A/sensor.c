#include "sensor.h"
#include <stddef.h>
static bool valid(uint16_t raw) { return raw <= 4095U; }
bool Sensor_ToMillivolts(uint16_t raw, uint16_t *mv)
{
    if (!mv || !valid(raw)) return false;
    *mv = (uint16_t)(((uint32_t)raw * 3300U + 2047U) / 4095U);
    return true;
}
