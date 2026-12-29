#include "check.h"
#include <stdint.h>
#include <inttypes.h>
volatile uint32_t reg=0xA5U;
uint32_t TwoReads(void)
{
    uint32_t a=reg&15U;
    uint32_t b=(reg>>4)&15U;
    return a+b;
}
uint32_t Snapshot(void)
{
    uint32_t v=reg;
    return (v&15U)+((v>>4)&15U);
}
int main(void)
{
    CHECK(TwoReads()==15U);
    CHECK(Snapshot()==15U);
    printf("Snapshot nibble sum=%" PRIu32 "\n",Snapshot());
}
