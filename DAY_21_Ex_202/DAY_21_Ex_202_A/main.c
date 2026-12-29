#include "config.h"
#include "check.h"
int main(void)
{
    Config active={100U,0U,0,800}, good={200U,2U,-100,900};
    CHECK(Config_Commit(&active,&good));
    printf("Interval=%u ms Channel=%u\n",(unsigned)active.interval_ms,(unsigned)active.channel);
    const Config invalid[]={{0U,2U,0,1},{200U,4U,0,1},{200U,2U,10,10},{1001U,0U,0,1}};
    for(size_t i=0;i<sizeof invalid/sizeof invalid[0];++i){ CHECK(!Config_Commit(&active,&invalid[i])); CHECK(active.interval_ms==200U && active.channel==2U && active.low==-100 && active.high==900); }
    CHECK(!Config_Commit(&active,NULL)); CHECK(Config_Commit(&active,&active));
    puts("Transactional configuration: PASS"); return 0;
}
