#include "check.h"
#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>
#include <math.h>
bool Quantize(double x,int32_t *out)
{
    if(!out||!isfinite(x))return false;
    double v=round(x);
    if(v<(double)INT32_MIN||v>(double)INT32_MAX)return false;
    *out=(int32_t)v;
    return true;
}
int main(void)
{
    int32_t v=0;
    CHECK(Quantize(2.5,&v)&&v==3);
    CHECK(Quantize(-2.5,&v)&&v==-3);
    CHECK(Quantize(2147483647.0,&v)&&v==INT32_MAX);
    CHECK(!Quantize(2147483647.5,&v)&&v==INT32_MAX);
    CHECK(!Quantize(NAN,&v));
    CHECK(!Quantize(INFINITY,&v));
    CHECK(Quantize(-2147483648.0,&v)&&v==INT32_MIN);
    printf("Last=%" PRId32 "; rounding and rejection PASS\n",v);
}
