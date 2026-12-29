#include "monitor.h"
#include <assert.h>
#include <stdio.h>
#include <inttypes.h>
typedef struct { int32_t value;bool online; } Mock_t;
static bool ReadMock(void *ctx,int32_t *v){Mock_t *m=ctx;if(!m->online)return false;*v=m->value;return true;}
typedef struct { bool relay,alarm,latched;unsigned events,faults; } Protection_t;
static void Protect(const Event_t *e,void *ctx)
{
    Protection_t *p=ctx;++p->events;
    if(e->status!=SAMPLE_OK){p->latched=true;++p->faults;}
    p->relay=!p->latched;p->alarm=p->latched;
}
static void Log(const Event_t *e,void *ctx)
{
    const Protection_t *p=ctx;static const char *const names[]={"OK","LIMIT","IO_ERROR"};
    printf("t=%" PRIu32 " sensor=%zu value=%" PRId32 " %s relay=%u alarm=%u\n",e->tick,e->id,e->value,names[e->status],(unsigned)p->relay,(unsigned)p->alarm);
}
int main(void)
{
    Monitor_t m={0};Protection_t p={0};Mock_t temp={365,true},voltage={3300,true};
    assert(Monitor_AddSensor(&m,ReadMock,&temp,0,100,800));assert(Monitor_AddSensor(&m,ReadMock,&voltage,0,200,5000));
    assert(!Monitor_AddSensor(&m,ReadMock,&temp,0,100,800));
    assert(Monitor_Subscribe(&m,Protect,&p));assert(!Monitor_Subscribe(&m,Protect,&p));assert(Monitor_Subscribe(&m,Log,&p));
    assert(Monitor_Poll(&m,99)&&p.events==0&&!p.relay);
    assert(Monitor_Poll(&m,100)&&p.events==1&&p.relay&&!p.alarm);
    temp.value=850;assert(Monitor_Poll(&m,200)&&p.events==3&&p.latched&&!p.relay&&p.alarm);
    temp.value=400;assert(Monitor_Poll(&m,300)&&p.events==4&&p.latched&&!p.relay);
    voltage.online=false;assert(Monitor_Poll(&m,400)&&p.events==6&&p.faults==2&&p.alarm);
    assert(Monitor_Poll(&m,400)&&p.events==6);
    printf("Events=%u Faults=%u Latch=%s\n",p.events,p.faults,p.latched?"ACTIVE":"CLEAR");
    puts("All checks: PASSED");
}
