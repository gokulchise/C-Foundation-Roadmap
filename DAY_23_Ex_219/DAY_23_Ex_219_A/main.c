#include "check.h"
#define DEBUG_ENABLED 0
unsigned Compute(void)
{
    if(DEBUG_ENABLED) return 999U;
    return 6U*7U;
}
int main(void)
{
    CHECK(Compute()==42U);
    printf("Constant result=%u\n",Compute());
}
