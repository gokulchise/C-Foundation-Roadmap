#include "check.h"
#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>
bool Calibrate(int32_t raw,int32_t gain_ppm,int32_t offset,int32_t *out)
{
    if(!out)return false;
    int64_t p=(int64_t)raw*gain_ppm;
    int64_t v=(p>=0?p+500000:p-500000)/1000000+offset;
    if(v<INT32_MIN||v>INT32_MAX)return false;
    *out=(int32_t)v;
    return true;
}
int main(void)
{
    int32_t v=0;
    CHECK(Calibrate(1000,1020000,-10,&v)&&v==1010);
    printf("Calibrated=%" PRId32 "\n",v);
    CHECK(Calibrate(-1,500000,0,&v)&&v==-1);
    CHECK(!Calibrate(INT32_MAX,INT32_MAX,0,&v)&&v==-1);
    puts("Signed rounding and overflow rejection PASS");
}
