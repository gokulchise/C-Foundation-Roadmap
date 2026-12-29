#include "frame.h"
#include <stdio.h>
#include <assert.h>
int main(void){uint8_t b[16];const uint8_t p[]={42,7};size_t n=frame_write(42,p,sizeof p,b,sizeof b);Frame f;
    assert(n==8&&frame_read(b,n,&f));assert(f.seq==42&&f.len==2&&f.payload[0]==42);
    printf("Version=1 Sequence=%u Length=%zu CRC=OK\n",(unsigned)f.seq,f.len);
    b[4]^=1U;assert(!frame_read(b,n,&f));assert(f.seq==42);b[4]^=1U;
    b[0]=2;assert(!frame_read(b,n,&f));assert(!frame_read(b,n-1,&f));puts("Corruption, version and length rejection: PASS");return 0;}
