#ifndef SERVICE_H
#define SERVICE_H
#include <stdint.h>
typedef enum { BUS_OK, BUS_TIMEOUT, BUS_NACK } BusStatus;
typedef enum { SERVICE_OK, SERVICE_BAD_ARG, SERVICE_UNAVAILABLE } ServiceStatus;
typedef struct { BusStatus cause; unsigned failures; } Diagnostic;
typedef BusStatus (*Read)(void *,uint16_t *);
ServiceStatus Service_Read(Read read,void *ctx,uint16_t *out,Diagnostic *diag);
#endif
