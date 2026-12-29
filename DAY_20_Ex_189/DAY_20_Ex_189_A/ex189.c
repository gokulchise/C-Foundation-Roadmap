#include "tick.h"
#include <assert.h>
#include <stdio.h>
static bool make_deadline(uint32_t now,uint32_t delay,uint32_t *out){
    if(!out||delay>=HALF_RANGE)return false;
    *out=now+delay;return true;
}
int main(void){uint32_t d=0;assert(make_deadline(UINT32_MAX-9U,20U,&d)&&d==10U);
    assert(!reached(UINT32_MAX,d));assert(!reached(9U,d));assert(reached(10U,d));assert(reached(11U,d));
    assert(!make_deadline(0,HALF_RANGE,&d)&&d==10U);assert(!make_deadline(0,1,NULL));
    puts("Deadline wraps to 10\nTick 9: PENDING\nTick 10: REACHED\nInvalid half-range interval rejected: PASS");return 0;}
