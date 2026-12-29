#include "config_service.h"
#include "check.h"
#include <inttypes.h>
#include <string.h>
static void packet(uint8_t p[6],uint8_t version,uint8_t channel,uint16_t interval,uint8_t enabled)
{ p[0]=version; p[1]=channel; p[2]=(uint8_t)(interval>>8); p[3]=(uint8_t)interval; p[4]=enabled; p[5]=0; for(size_t i=0;i<5U;++i) p[5]=(uint8_t)(p[5]+p[i]); }
static bool same(Config a,Config b){ return a.channel==b.channel && a.enabled==b.enabled && a.interval==b.interval && a.revision==b.revision; }
int main(void)
{
    Config c={0U,0U,100U,0U}; uint8_t p[7]={0}; packet(p,1U,2U,200U,1U);
    CHECK(Config_Apply(&c,p,6U)==CFG_OK && c.channel==2U && c.enabled==1U && c.interval==200U && c.revision==1U);
    Config saved=c;
    static const struct { uint8_t version,channel,enabled; uint16_t interval; ConfigStatus expected; } cases[]={
        {2U,2U,1U,200U,CFG_VERSION},{1U,4U,1U,200U,CFG_RANGE},{1U,2U,2U,200U,CFG_RANGE},
        {1U,2U,1U,9U,CFG_RANGE},{1U,2U,1U,1001U,CFG_RANGE}
    };
    for(size_t i=0;i<sizeof cases/sizeof cases[0];++i){ packet(p,cases[i].version,cases[i].channel,cases[i].interval,cases[i].enabled); CHECK(Config_Apply(&c,p,6U)==cases[i].expected && same(c,saved)); }
    packet(p,1U,2U,200U,1U);
    for(size_t n=0;n<6U;++n) CHECK(Config_Apply(&c,p,n)==CFG_LENGTH && same(c,saved));
    CHECK(Config_Apply(&c,p,7U)==CFG_LENGTH && same(c,saved));
    /* Every one-bit corruption of the valid packet must be rejected. */
    for(size_t i=0;i<6U;++i) for(unsigned bit=0;bit<8U;++bit){ uint8_t corrupt[6]; memcpy(corrupt,p,6U); corrupt[i]^=(uint8_t)(1U<<bit); CHECK(Config_Apply(&c,corrupt,6U)==CFG_CHECKSUM && same(c,saved)); }
    CHECK(Config_Apply(&c,NULL,6U)==CFG_BAD_ARG && same(c,saved)); CHECK(Config_Apply(NULL,p,6U)==CFG_BAD_ARG);
    packet(p,1U,0U,10U,0U); CHECK(Config_Apply(&c,p,6U)==CFG_OK && c.interval==10U && c.revision==2U);
    packet(p,1U,3U,1000U,1U); CHECK(Config_Apply(&c,p,6U)==CFG_OK && c.interval==1000U && c.revision==3U);
    printf("Channel=%u Interval=%u Enabled=%u Revision=%" PRIu32 "\n",(unsigned)c.channel,(unsigned)c.interval,(unsigned)c.enabled,c.revision);
    c.revision=UINT32_MAX; saved=c; CHECK(Config_Apply(&c,p,6U)==CFG_REVISION && same(c,saved));
    puts("48 bit corruptions, malformed inputs, boundaries, transactional commit: PASS"); return 0;
}
