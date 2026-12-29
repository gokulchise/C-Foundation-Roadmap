#include "check.h"
#include <stdint.h>
static uint8_t increment(uint8_t v){ return v==UINT8_MAX ? v : (uint8_t)(v+1U); }
int main(void)
{
    CHECK(increment(0U)==1U);
    CHECK(increment(254U)==255U);
    CHECK(increment(255U)==255U);
#ifdef DEMO_FAILURE
    CHECK(increment(255U)==0U); /* Intentional negative test. */
#endif
    puts("Three saturation checks: PASS");
    return 0;
}
