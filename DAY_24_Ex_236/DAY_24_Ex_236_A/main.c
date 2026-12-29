#include "check.h"
#include "pipeline.h"
#include <inttypes.h>
int main(void)
{
    Pipeline p=
    {
        0
    };
    Reading v;
    CHECK(Pipeline_Update(&p,2048,&v));
    CHECK(v.mv==1650&&v.calibrated==1673&&v.filtered==1673&&!v.alarm);
    printf("raw=2048 mv=%" PRId32 " cal=%" PRId32 " filtered=%" PRId32 "\n",v.mv,v.calibrated,v.filtered);
    CHECK(Pipeline_Update(&p,4095,&v));
    printf("raw=4095 mv=%" PRId32 " cal=%" PRId32 " filtered=%" PRId32 "\n",v.mv,v.calibrated,v.filtered);
    CHECK(v.filtered==2094&&!v.alarm);
    int64_t saved=p.q16;
    int32_t old=v.filtered;
    CHECK(!Pipeline_Update(&p,4096,&v)&&p.q16==saved&&v.filtered==old);
    for(unsigned i=0;i<32;i++)CHECK(Pipeline_Update(&p,4095,&v));
    CHECK(v.alarm&&v.filtered==3356);
    printf("Settled=%" PRId32 " alarm=%s\n",v.filtered,v.alarm?"ON":"OFF");
    puts("Calibration, filter, alarm and invalid-input preservation PASS");
}
