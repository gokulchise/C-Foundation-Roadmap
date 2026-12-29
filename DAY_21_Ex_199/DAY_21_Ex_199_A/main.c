#include "bus.h"
#include "check.h"
typedef struct { uint8_t reg; bool fail; unsigned writes; } Mock;
static bool read_reg(void *ctx,uint8_t addr,uint8_t *out)
{ Mock *m=ctx; if(m->fail || addr!=1U) return false; *out=m->reg; return true; }
static bool write_reg(void *ctx,uint8_t addr,uint8_t value)
{ Mock *m=ctx; if(m->fail || addr!=1U) return false; m->reg=value; ++m->writes; return true; }
int main(void)
{
    Mock m={0xA0U,false,0U}; Bus b={&m,read_reg,write_reg};
    CHECK(Driver_Enable(&b) && m.reg==0xA4U && m.writes==1U);
    printf("Register=0x%02X\n",(unsigned)m.reg);
    m.fail=true; CHECK(!Driver_Enable(&b) && m.writes==1U && m.reg==0xA4U);
    CHECK(!Driver_Enable(NULL)); puts("Injected read failure and bit preservation: PASS"); return 0;
}
