#include "check.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
bool Transform(const uint8_t *in,size_t n,uint8_t *scratch,size_t cap)
{
    if(!in||!scratch||n>cap)return false;
    for(size_t i=0;i<n;i++)scratch[i]=(uint8_t)(in[i]^0x55U);
    return true;
}
unsigned LocalBuffer(const uint8_t *in,size_t n)
{
    uint8_t tmp[256];
    if(!Transform(in,n,tmp,sizeof tmp))return 0;
    unsigned sum=0;
    for(size_t i=0;i<n;i++)sum+=tmp[i];
    return sum;
}
static uint8_t scratch[256];
int main(void)
{
    const uint8_t in[]=
    {
        0x55,0xAA,0
    };
    CHECK(Transform(in,3,scratch,sizeof scratch));
    CHECK(scratch[0]==0&&scratch[1]==255&&scratch[2]==85);
    CHECK(!Transform(in,3,scratch,2));
    CHECK(scratch[1]==255);
    CHECK(LocalBuffer(in,3)==340U);
    puts("Caller-owned scratch; capacity and result PASS");
}
