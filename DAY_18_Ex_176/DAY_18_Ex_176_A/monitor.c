#include "monitor.h"
bool Monitor_AddSensor(Monitor_t *m,ReadFn read,void *ctx,uint32_t now,uint32_t period,int32_t limit)
{
    if(!m||!read||m->running||m->sensor_count==SENSOR_CAPACITY||period==0U||period>INT32_MAX)return false;
    m->sensors[m->sensor_count++]=(Sensor_t){read,ctx,period,now,limit};return true;
}
bool Monitor_Subscribe(Monitor_t *m,Observer fn,void *ctx)
{
    if(!m||!fn||m->running||m->observer_count==OBSERVER_CAPACITY)return false;
    for(size_t i=0;i<m->observer_count;i++)if(m->observers[i].fn==fn&&m->observers[i].ctx==ctx)return false;
    m->observers[m->observer_count++]=(Observer_t){fn,ctx};return true;
}
bool Monitor_Poll(Monitor_t *m,uint32_t now)
{
    if(!m||m->running)return false;
    m->running=true;
    for(size_t i=0;i<m->sensor_count;i++){
        Sensor_t *s=&m->sensors[i];
        if((uint32_t)(now-s->last)<s->period)continue;
        s->last=now; /* At most one sample per poll; missed periods coalesced. */
        Event_t event={i,0,SAMPLE_IO_ERROR,now};int32_t sample=0;
        if(s->read(s->ctx,&sample)){event.value=sample;event.status=sample>s->limit?SAMPLE_LIMIT:SAMPLE_OK;}
        for(size_t j=0;j<m->observer_count;j++)m->observers[j].fn(&event,m->observers[j].ctx);
    }
    m->running=false;return true;
}
