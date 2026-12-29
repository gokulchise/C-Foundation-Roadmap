#include "encoder.h"
#include "check.h"
#include <string.h>
int main(void)
{
    uint8_t buf[10]; const uint8_t expected[]={0xAA,0x12,0x34,0x8C};
    for(size_t cap=0;cap<=8U;++cap){
        memset(buf,0xA5,sizeof buf); size_t written=99U;
        bool ok=Encode(0x1234U,buf+1,cap,&written); CHECK(ok==(cap>=4U));
        CHECK(buf[0]==0xA5 && buf[9]==0xA5);
        if(ok){ CHECK(written==4U && memcmp(buf+1,expected,4U)==0); for(size_t i=5;i<sizeof buf;++i) CHECK(buf[i]==0xA5); }
        else { CHECK(written==99U); for(size_t i=0;i<sizeof buf;++i) CHECK(buf[i]==0xA5); }
    }
    size_t n=99U; CHECK(!Encode(0U,NULL,4U,&n) && n==99U);
    CHECK(!Encode(0U,buf,4U,NULL));
    puts("AA 12 34 8C"); puts("All 9 capacities and guard bytes: PASS"); return 0;
}
