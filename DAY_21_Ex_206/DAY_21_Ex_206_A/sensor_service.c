#include "sensor_service.h"
static bool config_ok(const Config *c){ return c && c->interval>=10U && c->interval<=10000U && c->low<c->high; }
Status Service_Start(Service *s,const SensorOps *ops,Clock clock,void *ctx,const Config *c)
{
    if(!s || !ops || !clock || !config_ok(c) || ops->abi!=SENSOR_ABI || !(ops->caps&SENSOR_CAP_READ) || !ops->init || !ops->read || !ops->close) return BAD_ARG;
    if(s->started) return ALREADY_STARTED;
    Service next={.ops=*ops,.clock=clock,.clock_ctx=ctx,.cfg=*c};
    if(!next.ops.init(next.ops.ctx)) return IO_ERROR;
    next.last=clock(ctx); next.started=true; *s=next; return OK;
}
Status Service_Configure(Service *s,const Config *c)
{ if(!s || !config_ok(c)) return BAD_ARG; if(!s->started) return NOT_READY; s->cfg=*c; return OK; }
Status Service_Poll(Service *s)
{
    if(!s) return BAD_ARG;
    if(!s->started) return NOT_READY;
    uint32_t now=s->clock(s->clock_ctx); if((uint32_t)(now-s->last)<s->cfg.interval) return NOT_DUE;
    s->last=now; int32_t v=0;
    if(!s->ops.read(s->ops.ctx,&v) || v<s->cfg.low || v>s->cfg.high){ if(s->errors<UINT32_MAX) ++s->errors; return IO_ERROR; }
    s->value=v; s->valid=true; return OK;
}
Status Service_Get(const Service *s,int32_t *out)
{ if(!s || !out) return BAD_ARG; if(!s->started || !s->valid) return NOT_READY; *out=s->value; return OK; }
void Service_Stop(Service *s){ if(s && s->started){ s->started=false; s->valid=false; s->ops.close(s->ops.ctx); } }
