#ifndef SUPERVISOR_H
#define SUPERVISOR_H
#include "tick.h"
#define SENSOR_TEMP UINT32_C(1)
#define SENSOR_VOLTAGE UINT32_C(2)
typedef struct {uint32_t last,max_age;bool seen,healthy;} Freshness;
typedef struct {Freshness temp,voltage;bool relay;uint32_t stale_mask;} Supervisor;
void supervisor_init(Supervisor *s);
void supervisor_event(Supervisor *s,uint32_t source,uint32_t now,bool ok);
void supervisor_poll(Supervisor *s,uint32_t now);
#endif
