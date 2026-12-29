#include <stdint.h>
#include <assert.h>
#include <stdio.h>
#define EV_RX UINT32_C(1)
#define EV_TIMER UINT32_C(2)
#define EV_FAULT UINT32_C(4)
static void post(uint32_t *pending,uint32_t bits){*pending|=bits;}
static uint32_t take(uint32_t *pending){uint32_t result=*pending;*pending=0;return result;}
int main(void){uint32_t pending=0;post(&pending,EV_RX);post(&pending,EV_RX);post(&pending,EV_TIMER);post(&pending,EV_FAULT);
    uint32_t events=take(&pending);assert(events==7U&&pending==0);
    if(events&EV_FAULT)puts("FAULT handled");
    if(events&EV_RX)puts("RX handled once");
    if(events&EV_TIMER)puts("TIMER handled");
    assert(take(&pending)==0);puts("Repeated event coalesced: PASS");return 0;}
