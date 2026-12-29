#include "sensor_service.h"
#include "check.h"
#include <inttypes.h>
typedef struct { bool fail; unsigned init,close; int32_t sample; } Fake;
static bool init(void *p){ Fake *f=p; ++f->init; return !f->fail; }
static bool read(void *p,int32_t *v){ Fake *f=p; if(f->fail) return false; *v=f->sample; return true; }
static void close_driver(void *p){ ++((Fake *)p)->close; }
static uint32_t now(void *p){ return *(uint32_t *)p; }
int main(void)
{
    Service s={0}; Fake f={.sample=365}; uint32_t tick=0; int32_t value=-1;
    SensorOps ops={SENSOR_ABI,SENSOR_CAP_READ,&f,init,read,close_driver}; Config cfg={100U,-400,1250};
    CHECK(Service_Start(&s,&ops,now,&tick,&cfg)==OK); CHECK(Service_Start(&s,&ops,now,&tick,&cfg)==ALREADY_STARTED);
    CHECK(Service_Get(&s,&value)==NOT_READY && value==-1); tick=99U; CHECK(Service_Poll(&s)==NOT_DUE);
    tick=100U; CHECK(Service_Poll(&s)==OK && Service_Get(&s,&value)==OK && value==365);
    printf("100 ms: sample=%" PRId32 " (0.1 C units)\n",value);
    f.fail=true; tick=200U; CHECK(Service_Poll(&s)==IO_ERROR && s.errors==1U); CHECK(Service_Get(&s,&value)==OK && value==365);
    puts("200 ms: I/O error, last good sample retained");
    Config invalid={0U,0,1}; CHECK(Service_Configure(&s,&invalid)==BAD_ARG && s.cfg.interval==100U);
    f.fail=false; f.sample=400; tick=300U; CHECK(Service_Poll(&s)==OK && Service_Get(&s,&value)==OK && value==400);
    Service_Stop(&s); Service_Stop(&s); CHECK(f.init==1U && f.close==1U && Service_Poll(&s)==NOT_READY);
    puts("Recovery, configuration, lifecycle: PASS"); return 0;
}
