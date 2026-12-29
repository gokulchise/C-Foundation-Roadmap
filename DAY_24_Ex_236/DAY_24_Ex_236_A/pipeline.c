#include "pipeline.h"
bool Pipeline_Update(Pipeline *p,uint16_t raw,Reading *out)
{
    if(!p||!out||raw>4095U)return false;
    Reading v;
    v.mv=(int32_t)(((uint32_t)raw*3300U+2047U)/4095U);
    v.calibrated=(int32_t)(((int64_t)v.mv*1020000+500000)/1000000-10);
    int64_t target=(int64_t)v.calibrated*65536;
    Pipeline t=*p;
    if(!t.valid)
    {
        t.q16=target;
        t.valid=true;
    }
    else t.q16+=(target-t.q16)/4;
    v.filtered=(int32_t)((t.q16>=0?t.q16+32768:t.q16-32768)/65536);
    v.alarm=v.filtered>3000;
    *p=t;
    *out=v;
    return true;
}
