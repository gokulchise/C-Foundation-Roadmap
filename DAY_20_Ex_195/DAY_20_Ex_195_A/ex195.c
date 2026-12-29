#include "transaction.h"
#include <stdio.h>
#include <assert.h>
int main(void){Transaction t={0};assert(tx_start(&t,100,20));assert(!tx_start(&t,101,20));assert(tx_poll(&t,110,false,false,0)==BUSY);
    assert(tx_poll(&t,119,true,true,3500)==DONE&&t.result==3500);puts("Transaction 1: DONE (3500)");
    assert(tx_start(&t,UINT32_MAX-9U,20));assert(tx_poll(&t,9,false,false,0)==BUSY);assert(tx_poll(&t,10,true,true,123)==TIMEOUT&&t.result==3500);puts("Transaction 2: TIMEOUT across rollover");
    assert(tx_start(&t,1000,50));assert(tx_poll(&t,1001,true,false,0)==IO_ERROR);puts("Transaction 3: IO_ERROR");
    assert(!tx_start(&t,0,HALF_RANGE));puts("Busy, deadline and result preservation: PASS");return 0;}
