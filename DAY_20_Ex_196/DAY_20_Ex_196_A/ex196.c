#include "supervisor.h"
#include <assert.h>
#include <stdio.h>
static void show(const char *label,const Supervisor *s){printf("%s: stale=0x%02X relay=%s\n",label,(unsigned)s->stale_mask,s->relay?"ON":"OFF");}
int main(void){Supervisor s;supervisor_init(&s);assert(!s.relay);show("Startup",&s);
    supervisor_event(&s,SENSOR_TEMP,0,true);assert(!s.relay);supervisor_event(&s,SENSOR_VOLTAGE,0,true);assert(s.relay);show("Both fresh",&s);
    supervisor_poll(&s,150);assert(!s.relay&&s.stale_mask==SENSOR_TEMP);show("Temperature stale",&s);
    supervisor_event(&s,SENSOR_TEMP,150,true);assert(s.relay);show("Temperature restored",&s);
    supervisor_event(&s,SENSOR_VOLTAGE,160,false);assert(!s.relay&&s.stale_mask==SENSOR_VOLTAGE);show("Voltage I/O failure",&s);
    supervisor_event(&s,SENSOR_VOLTAGE,170,true);assert(s.relay);show("Both recovered",&s);
    supervisor_init(&s);supervisor_event(&s,SENSOR_TEMP,UINT32_MAX-49U,true);supervisor_event(&s,SENSOR_VOLTAGE,UINT32_MAX-49U,true);
    supervisor_poll(&s,99);assert(s.relay);supervisor_poll(&s,100);assert(!s.relay&&s.stale_mask==SENSOR_TEMP);show("Rollover expiry",&s);
    puts("Freshness supervision: PASS");return 0;}
