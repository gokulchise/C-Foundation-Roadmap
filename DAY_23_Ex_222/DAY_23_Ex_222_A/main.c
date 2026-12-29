#include "check.h"
#include <stdint.h>
#include <inttypes.h>
static inline uint32_t Field(uint32_t r)
{
    return (r>>8)&UINT32_C(255);
}
uint32_t ReadField(uint32_t r)
{
    return Field(r);
}
int main(void)
{
    CHECK(ReadField(0xABCDU)==0xABU);
    printf("Field=0x%02" PRIX32 "\n",ReadField(0xABCDU));
}
