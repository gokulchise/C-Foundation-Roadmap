#include "config_service.h"
ConfigStatus Config_Apply(Config *c,const uint8_t *p,size_t n)
{
    if(!c || !p) return CFG_BAD_ARG;
    if(n!=6U) return CFG_LENGTH;
    uint8_t checksum=0; for(size_t i=0;i<5U;++i) checksum=(uint8_t)(checksum+p[i]);
    if(checksum!=p[5]) return CFG_CHECKSUM;
    if(p[0]!=1U) return CFG_VERSION;
    uint16_t interval=(uint16_t)(((uint16_t)p[2]<<8)|p[3]);
    if(p[1]>=4U || interval<10U || interval>1000U || p[4]>1U) return CFG_RANGE;
    if(c->revision==UINT32_MAX) return CFG_REVISION;
    Config next={.channel=p[1],.enabled=p[4],.interval=interval,.revision=c->revision+1U};
    *c=next; return CFG_OK;
}
