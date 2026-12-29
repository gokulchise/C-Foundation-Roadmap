#include "check.h"
#include <stdint.h>
#include <stdbool.h>
#include <inttypes.h>
typedef struct
{
    bool valid;
    int64_t q16;
}
Filter;
int32_t Update(Filter *f,int32_t x)
{
    int64_t target=(int64_t)x*65536;
    if(!f->valid)
    {
        f->q16=target;
        f->valid=true;
    }
    else f->q16+=(target-f->q16)/4;
    return (int32_t)((f->q16>=0?f->q16+32768:f->q16-32768)/65536);
}
int main(void)
{
    Filter f=
    {
        0
    };
    CHECK(Update(&f,0)==0);
    int32_t a=Update(&f,100),b=Update(&f,100),c=Update(&f,100);
    printf("Step: %" PRId32 ", %" PRId32 ", %" PRId32 "\n",a,b,c);
    CHECK(a==25&&b==44&&c==58);
    for(int i=0;i<100;i++)(void)Update(&f,100);
    CHECK(Update(&f,100)==100);
    Filter g=
    {
        0
    };
    CHECK(Update(&g,-10)==-10);
    CHECK(Update(&g,-110)==-35);
    puts("Step, convergence and signed input PASS");
}
