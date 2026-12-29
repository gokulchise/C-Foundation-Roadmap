#include "check.h"
#include "codec.h"
#include <string.h>
int main(void)
{
    uint8_t f[5],id=0;
    uint16_t value=0;
    for(unsigned i=0;i<=65535U;i++)
    {
        CHECK(Encode(2,(uint16_t)i,f,5));
        CHECK(Decode(f,5,&id,&value)&&id==2&&value==i);
    }
    CHECK(Encode(2,3500,f,5));
    for(size_t i=0;i<5;i++)printf("%02X%s",(unsigned)f[i],i==4?"\n":" ");
    f[4]^=1U;
    CHECK(!Decode(f,5,&id,&value)&&id==2&&value==65535U);
    CHECK(!Encode(2,5,f,4));
    puts("65536 round trips and invalid input PASS");
}
