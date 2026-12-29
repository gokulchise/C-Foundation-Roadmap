#include "check.h"
#include <stdint.h>
#include <inttypes.h>
int16_t Q15_Mul(int16_t a,int16_t b)
{
    int32_t p=(int32_t)a*b;
    int32_t q=(p>=0?p+16384:p-16384)/32768;
    if(q>INT16_MAX)q=INT16_MAX;
    if(q<INT16_MIN)q=INT16_MIN;
    return (int16_t)q;
}
int main(void)
{
    CHECK(Q15_Mul(16384,16384)==8192);
    CHECK(Q15_Mul(INT16_MIN,INT16_MIN)==INT16_MAX);
    CHECK(Q15_Mul(-1,16384)==-1);
    CHECK(Q15_Mul(1,16384)==1);
    CHECK(Q15_Mul(INT16_MIN,32767)==-32767);
    printf("0.5 x 0.5 = %" PRId16 "/32768; Q15 tests PASS\n",Q15_Mul(16384,16384));
}
