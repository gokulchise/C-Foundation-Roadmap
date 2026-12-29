#include "lifecycle.h"
#include "check.h"
typedef struct { int fail; unsigned log[6],n; } Mock;
static bool acquire(void *ctx,unsigned i){ Mock *m=ctx; m->log[m->n++]=i; return (int)i!=m->fail; }
static void release(void *ctx,unsigned i){ Mock *m=ctx; m->log[m->n++]=10U+i; }
int main(void)
{
    Mock m={.fail=2}; Lifecycle l={acquire,release,&m,0U};
    CHECK(!Lifecycle_Start(&l) && l.count==0U && m.n==5U && m.log[3]==11U && m.log[4]==10U);
    puts("Acquire 0,1; fail 2; release 1,0");
    m=(Mock){.fail=-1}; CHECK(Lifecycle_Start(&l) && l.count==3U);
    CHECK(!Lifecycle_Start(&l)); Lifecycle_Stop(&l); Lifecycle_Stop(&l);
    CHECK(m.n==6U && m.log[3]==12U && m.log[4]==11U && m.log[5]==10U);
    puts("Reverse-order cleanup: PASS"); return 0;
}
