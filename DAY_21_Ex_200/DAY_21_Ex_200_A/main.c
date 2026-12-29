#include "start.h"
#include "check.h"
typedef struct { Step trace[3]; unsigned count; int fail; } Recorder;
static bool record(void *ctx,Step s)
{ Recorder *r=ctx; CHECK(r->count<3U); r->trace[r->count++]=s; return (int)s!=r->fail; }
int main(void)
{
    Recorder r={.fail=-1}; CHECK(Start_Device(record,&r));
    CHECK(r.count==3U && r.trace[0]==RESET && r.trace[1]==CONFIGURE && r.trace[2]==ENABLE);
    puts("RESET -> CONFIGURE -> ENABLE");
    for(int i=0;i<3;++i){ r=(Recorder){.fail=i}; CHECK(!Start_Device(record,&r)); CHECK(r.count==(unsigned)i+1U); }
    CHECK(!Start_Device(NULL,&r)); puts("All failure cutoffs: PASS"); return 0;
}
