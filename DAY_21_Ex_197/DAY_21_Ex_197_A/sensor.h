#ifndef SENSOR_H
#define SENSOR_H
#include <stdbool.h>
#include <stdint.h>
bool Sensor_ToMillivolts(uint16_t raw, uint16_t *mv);
#endif
