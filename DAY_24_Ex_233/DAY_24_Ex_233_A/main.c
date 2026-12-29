#include "check.h"
#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>
typedef struct
{
    int32_t x,y;
}
Knot;
bool Interpolate(const Knot *k,size_t n,int32_t x,int32_t *out)
{
    if(!k||!out||n<2)return false;
    for(size_t i=1;i<n;i++)if(k[i].x<=k[i-1].x)return false;
    if(x<k[0].x||x>k[n-1].x)return false;
    for(size_t i=1;i<n;i++)
    {
        if(x<=k[i].x)
        {
            int64_t dy=(int64_t)k[i].y-k[i-1].y;
            uint64_t dx=(uint64_t)((int64_t)x-k[i-1].x),span=(uint64_t)((int64_t)k[i].x-k[i-1].x);
            uint64_t mag=(uint64_t)(dy<0?-dy:dy);
            int64_t step=(int64_t)(mag*dx/span);
            *out=(int32_t)((int64_t)k[i-1].y+(dy<0?-step:step));
            return true;
        }
    }
    return false;
}
int main(void)
{
    Knot k[]=
    {
        {
            0,-100
        },
        {
            100,100
        },
        {
            200,-100
        }
    };
    int32_t v=0;
    CHECK(Interpolate(k,3,50,&v)&&v==0);
    CHECK(Interpolate(k,3,150,&v)&&v==0);
    CHECK(Interpolate(k,3,200,&v)&&v==-100);
    CHECK(!Interpolate(k,3,201,&v)&&v==-100);
    Knot edge[]=
    {
        {
            INT32_MIN,INT32_MAX
        },
        {
            INT32_MAX,INT32_MIN
        }
    };
    CHECK(Interpolate(edge,2,0,&v)&&v==-1);
    puts("Signed slopes, endpoints and extreme interpolation PASS");
}
