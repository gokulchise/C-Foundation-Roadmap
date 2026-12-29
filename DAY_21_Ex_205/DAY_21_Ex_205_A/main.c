#include "limiter.h"
#include "check.h"
static uint32_t clock_now(void *ctx){ return *(uint32_t *)ctx; }
int main(void)
{
    uint32_t now=UINT32_MAX-49U; Limiter l={clock_now,&now,100U,0U,false};
    CHECK(Limiter_Allow(&l)); CHECK(!Limiter_Allow(&l));
    now=49U; CHECK(!Limiter_Allow(&l)); now=50U; CHECK(Limiter_Allow(&l));
    puts("First event accepted; next accepted after 100 ms across rollover");
    now=149U; CHECK(!Limiter_Allow(&l)); now=150U; CHECK(Limiter_Allow(&l));
    puts("Injected clock boundary tests: PASS"); return 0;
}
