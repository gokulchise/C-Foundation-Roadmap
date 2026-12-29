#ifndef SENSOR_SERVICE_H
#define SENSOR_SERVICE_H
#include <stdbool.h>
#include <stdint.h>
#define SENSOR_ABI 1U
#define SENSOR_CAP_READ UINT32_C(1)
typedef enum { OK, BAD_ARG, NOT_READY, NOT_DUE, IO_ERROR, ALREADY_STARTED } Status;
typedef struct { unsigned abi; uint32_t caps; void *ctx; bool (*init)(void *); bool (*read)(void *,int32_t *); void (*close)(void *); } SensorOps;
typedef uint32_t (*Clock)(void *);
typedef struct { uint32_t interval; int32_t low,high; } Config;
typedef struct { SensorOps ops; Clock clock; void *clock_ctx; Config cfg; bool started,valid; uint32_t last,errors; int32_t value; } Service;
Status Service_Start(Service *,const SensorOps *,Clock,void *,const Config *);
Status Service_Configure(Service *,const Config *);
Status Service_Poll(Service *);
Status Service_Get(const Service *,int32_t *);
void Service_Stop(Service *);
#endif
