#include "parser.h"
bool Parse(const uint8_t *p,size_t n,Frame *out)
{
    if(!p || !out || n<3U || p[0]<1U || p[0]>3U || p[1]>8U || n!=(size_t)p[1]+3U) return false;
    uint8_t sum=0; for(size_t i=0;i<n-1U;++i) sum=(uint8_t)(sum+p[i]);
    if(sum!=p[n-1U]) return false;
    Frame temp={.type=p[0],.len=p[1]}; for(size_t i=0;i<temp.len;++i) temp.data[i]=p[i+2U];
    *out=temp; return true;
}
