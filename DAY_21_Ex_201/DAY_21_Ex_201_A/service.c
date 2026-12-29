#include "service.h"
#include <limits.h>
ServiceStatus Service_Read(Read read,void *ctx,uint16_t *out,Diagnostic *diag)
{
    uint16_t value=0;
    if(!read || !out || !diag) return SERVICE_BAD_ARG;
    BusStatus status=read(ctx,&value); diag->cause=status;
    if(status!=BUS_OK){ if(diag->failures<UINT_MAX) ++diag->failures; return SERVICE_UNAVAILABLE; }
    *out=value; return SERVICE_OK;
}
