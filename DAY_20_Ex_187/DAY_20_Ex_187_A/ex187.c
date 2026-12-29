#include "tick.h"
#include <assert.h>
#include <stdio.h>
#include <inttypes.h>
int main(void){
    uint32_t start=UINT32_MAX-49U,now=50U;
    uint32_t dt=elapsed(now,start);
    assert(dt==100U);assert(elapsed(10U,10U)==0U);assert(elapsed(0U,UINT32_MAX)==1U);
    printf("Elapsed across rollover: %" PRIu32 " ms\n",dt);
    puts("Unsigned tick arithmetic: PASS");return 0;
}
