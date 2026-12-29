#include "check.h"
#include <stdbool.h>
typedef struct { unsigned live, log[3], released; int fail; } Fake;
static bool acquire(Fake *f,unsigned id){ if((int)id==f->fail) return false; CHECK((f->live&(1U<<id))==0U); f->live|=1U<<id; return true; }
static void release(Fake *f,unsigned id){ CHECK((f->live&(1U<<id))!=0U && f->released<3U); f->live&=~(1U<<id); f->log[f->released++]=id; }
static bool run(Fake *f)
{
    unsigned n=0;
    while(n<3U){ if(!acquire(f,n)) break; ++n; }
    bool ok=n==3U;
    while(n) release(f,--n);
    return ok;
}
int main(void)
{
    for(int fault=-1;fault<3;++fault){
        Fake f={.fail=fault}; unsigned acquired=fault<0?3U:(unsigned)fault;
        CHECK(run(&f)==(fault<0)); CHECK(f.live==0U && f.released==acquired);
        for(unsigned i=0;i<acquired;++i) CHECK(f.log[i]==acquired-1U-i);
        printf("Failure stage %d: released=%u, live=%u\n",fault,f.released,f.live);
    }
    puts("Every acquisition and cleanup path: PASS"); return 0;
}
