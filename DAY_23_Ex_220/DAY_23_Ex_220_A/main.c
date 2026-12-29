#include "check.h"
#include <stdint.h>
#include <inttypes.h>
uint32_t Reference(const uint32_t *a,size_t n,uint32_t offset,uint32_t gain)
{
    uint32_t s=0;
    for(size_t i=0;i<n;i++)s+=(a[i]+offset)*gain;
    return s;
}
uint32_t Hoisted(const uint32_t *a,size_t n,uint32_t offset,uint32_t gain)
{
    uint32_t s=0,bias=offset*gain;
    for(size_t i=0;i<n;i++)s+=a[i]*gain+bias;
    return s;
}
int main(void)
{
    uint32_t a[]=
    {
        10,20,30,UINT32_MAX
    };
    for(uint32_t g=0;g<100U;g++)CHECK(Reference(a,4,5,g)==Hoisted(a,4,5,g));
    CHECK(Hoisted(a,3,5,2)==150U);
    printf("Sum=%" PRIu32 "; 100 equivalence cases PASS\n",Hoisted(a,3,5,2));
}
