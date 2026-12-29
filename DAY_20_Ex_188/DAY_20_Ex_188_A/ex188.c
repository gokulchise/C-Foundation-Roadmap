#include "periodic.h"
#include <stdio.h>
#include <assert.h>
#include <inttypes.h>
int main(void){
    Periodic p={0U,100U};assert(periodic_poll(&p,99)==0);
    uint32_t n=periodic_poll(&p,350);assert(n==3&&p.anchor==300);
    printf("Poll 350 ms: due=%" PRIu32 ", anchor=%" PRIu32 " ms\n",n,p.anchor);
    assert(periodic_poll(&p,399)==0);assert(periodic_poll(&p,400)==1);
    Periodic wrap={UINT32_MAX-49U,100U};assert(periodic_poll(&wrap,50U)==1&&wrap.anchor==50U);
    Periodic invalid={0,0};assert(periodic_poll(&invalid,1)==0);
    puts("Phase preservation and rollover: PASS");return 0;
}
