#include "collector.h"
#include <stdio.h>
#include <assert.h>
static void received(const uint8_t *p,size_t n,void *ctx){unsigned *count=ctx;assert(n==2&&p[0]==0x11&&p[1]==0x22);++*count;puts("Frame received: 11 22");}
int main(void){Collector c={0};unsigned count=0;collect(&c,0x42,received,&count);collect(&c,FLAG,received,&count);
    for(size_t i=0;i<=COLLECT_CAP;i++)collect(&c,1,received,&count);
    const uint8_t stream[]={FLAG,0x11,0x22,FLAG,FLAG};for(size_t i=0;i<sizeof stream;i++)collect(&c,stream[i],received,&count);
    assert(count==1);puts("Noise and oversized frame discarded; resynchronization: PASS");return 0;}
