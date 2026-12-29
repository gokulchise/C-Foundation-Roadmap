#include "check.h"
#include <float.h>
#include <math.h>
int main(void)
{
    volatile double a=0.1,b=0.2;
    double s=a+b,t=0.3,next=nextafter(t,INFINITY);
    printf("radix=%d float bits=%d double bits=%d\n",FLT_RADIX,FLT_MANT_DIG,DBL_MANT_DIG);
    printf("sum=%.17g target=%.17g equal=%s next=%.17g\n",s,t,s==t?"YES":"NO",next);
    CHECK(next>t);
    puts("Representable-neighbor check PASS");
}
