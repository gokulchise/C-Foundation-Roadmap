#include "driver.h"
static volatile uint32_t odr;
#define MASK(p) (UINT32_C(1) << (p))
#define GENERATE(n,p,a) \
    _Static_assert((uintmax_t)(p)<32U && ((a)==0U || (a)==1U), "Invalid device"); \
    void n##_Set(bool on) { if (on == ((a)!=0U)) odr |= MASK(p); else odr &= ~MASK(p); } \
    void n##_Init(void) { n##_Set(false); } \
    bool n##_Get(void) { return ((odr & MASK(p)) != 0U) == ((a)!=0U); }
DEVICE_LIST(GENERATE)
#undef GENERATE
uint32_t Driver_ReadRegister(void) { return odr; }
