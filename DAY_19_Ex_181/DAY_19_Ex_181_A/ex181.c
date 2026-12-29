#include "config_decode.h"
#include <assert.h>
#include <stdio.h>
int main(void){Config c={100,0}; const uint8_t good[]={1,2,0,200,2,1,1};
    const uint8_t bad[]={1,2,0,50,2,1,2},dup[]={1,2,0,50,1,2,0,60,2,1,1};
    assert(config_decode(good,sizeof good,&c)); assert(c.interval==200&&c.enabled==1);
    printf("Interval=%u ms Enabled=%u\n",(unsigned)c.interval,(unsigned)c.enabled);
    assert(!config_decode(bad,sizeof bad,&c)); assert(!config_decode(dup,sizeof dup,&c));
    assert(!config_decode(good,sizeof good-1,&c)); assert(c.interval==200&&c.enabled==1);
    puts("Invalid, duplicate and truncated fields: rejected; configuration preserved"); return 0;}
