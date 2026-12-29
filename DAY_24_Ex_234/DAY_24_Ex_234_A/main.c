#include "check.h"
#include <stdbool.h>
#include <stdint.h>
#include <math.h>
#include <float.h>
typedef struct
{
    uint32_t n;
    double mean,m2;
}
Stats;
bool Add(Stats *s,double x)
{
    if(!s||!isfinite(x)||s->n==UINT32_MAX)return false;
    Stats t=*s;
    t.n++;
    double d=x-t.mean;
    t.mean+=d/(double)t.n;
    t.m2+=d*(x-t.mean);
    if(!isfinite(t.mean)||!isfinite(t.m2))return false;
    *s=t;
    return true;
}
bool Variance(const Stats *s,double *v)
{
    if(!s||!v||s->n<2)return false;
    *v=s->m2/(double)(s->n-1U);
    return true;
}
int main(void)
{
    Stats s=
    {
        0
    };
    double v=0;
    CHECK(!Variance(&s,&v));
    double a[]=
    {
        2,4,4,4,5,5,7,9
    };
    for(size_t i=0;i<8;i++)CHECK(Add(&s,a[i]));
    CHECK(Variance(&s,&v));
    CHECK(fabs(s.mean-5)<1e-12&&fabs(v-32.0/7.0)<1e-12);
    CHECK(!Add(&s,NAN)&&s.n==8);
    printf("Mean=%.3f Sample variance=%.6f\n",s.mean,v);
    puts("Streaming statistics PASS");
}
