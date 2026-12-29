#include "supervisor.h"
static bool fresh(const Freshness *f,uint32_t now){return f->seen&&f->healthy&&elapsed(now,f->last)<f->max_age;}
void supervisor_init(Supervisor *s){*s=(Supervisor){.temp={.max_age=150},.voltage={.max_age=250},.relay=false,.stale_mask=SENSOR_TEMP|SENSOR_VOLTAGE};}
void supervisor_poll(Supervisor *s,uint32_t now){
    s->stale_mask=0;
    if(!fresh(&s->temp,now))s->stale_mask|=SENSOR_TEMP;
    if(!fresh(&s->voltage,now))s->stale_mask|=SENSOR_VOLTAGE;
    /* Latch individual expiry until a new valid event, even across later tick wraps. */
    if(s->stale_mask&SENSOR_TEMP)s->temp.healthy=false;
    if(s->stale_mask&SENSOR_VOLTAGE)s->voltage.healthy=false;
    s->relay=s->stale_mask==0U;
}
void supervisor_event(Supervisor *s,uint32_t source,uint32_t now,bool ok){
    Freshness *f;
    if(source==SENSOR_TEMP)f=&s->temp;
    else if(source==SENSOR_VOLTAGE)f=&s->voltage;
    else return;
    f->last=now;f->seen=true;f->healthy=ok;supervisor_poll(s,now);
}
