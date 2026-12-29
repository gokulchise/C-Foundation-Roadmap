#ifndef MONITOR_H
#define MONITOR_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#define SENSOR_CAPACITY 2U
#define OBSERVER_CAPACITY 2U
typedef bool (*ReadFn)(void *,int32_t *);
typedef enum { SAMPLE_OK,SAMPLE_LIMIT,SAMPLE_IO_ERROR } SampleStatus_t;
typedef struct { size_t id;int32_t value;SampleStatus_t status;uint32_t tick; } Event_t;
typedef void (*Observer)(const Event_t *,void *);
typedef struct { ReadFn read;void *ctx;uint32_t period,last;int32_t limit; } Sensor_t;
typedef struct { Observer fn;void *ctx; } Observer_t;
typedef struct { Sensor_t sensors[SENSOR_CAPACITY];Observer_t observers[OBSERVER_CAPACITY];size_t sensor_count,observer_count;bool running; } Monitor_t;
bool Monitor_AddSensor(Monitor_t *,ReadFn,void *,uint32_t,uint32_t,int32_t);
bool Monitor_Subscribe(Monitor_t *,Observer,void *);
bool Monitor_Poll(Monitor_t *,uint32_t);
#endif
