#include "counter.h"
#include "check.h"
#include <inttypes.h>
int main(void)
{
    Counter *a=Counter_Open(), *b=Counter_Open(); uint32_t x=0;
    CHECK(a && b && a!=b && !Counter_Open());
    CHECK(Counter_Add(a, 10U) && Counter_Add(b, 20U));
    CHECK(Counter_Read(a,&x) && x==10U); printf("A=%" PRIu32 "\n",x);
    CHECK(Counter_Read(b,&x) && x==20U); printf("B=%" PRIu32 "\n",x);
    CHECK(!Counter_Add(a,UINT32_MAX));
    CHECK(Counter_Close(a) && !Counter_Read(a,&x) && x==20U);
    Counter *c=Counter_Open(); CHECK(c && Counter_Read(c,&x) && x==0U);
    CHECK(Counter_Close(b) && Counter_Close(c));
    puts("Pool capacity, overflow, lifecycle: PASS"); return 0;
}
