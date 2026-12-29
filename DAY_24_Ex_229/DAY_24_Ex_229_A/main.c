#include "check.h"
#include <math.h>
static double sum(const double *a,size_t n)
{
    double s=0,c=0;
    for(size_t i=0;i<n;i++)
    {
        double t=s+a[i];
        if(fabs(s)>=fabs(a[i]))c+=(s-t)+a[i];
        else c+=(a[i]-t)+s;
        s=t;
    }
    return s+c;
}
int main(void)
{
    double a[]=
    {
        1e16,1,-1e16
    },naive=0;
    for(size_t i=0;i<3;i++)naive+=a[i];
    double corrected=sum(a,3);
    printf("Naive=%.17g Compensated=%.17g\n",naive,corrected);
    CHECK(corrected==1);
    puts("Cancellation test PASS");
}
