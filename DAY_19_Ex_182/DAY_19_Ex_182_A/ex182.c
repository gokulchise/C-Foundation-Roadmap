#include "escape.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
int main(void){const uint8_t in[]={0x11,0x7E,0x7D,0x22};uint8_t framed[10],out[4];size_t n=0,m=0;
    assert(encode(in,sizeof in,framed,sizeof framed,&n)); assert(n==8);
    for(size_t i=0;i<n;i++) { printf("%02X ",(unsigned)framed[i]); }
    puts("");
    assert(decode_body(framed+1,n-2,out,sizeof out,&m)&&m==sizeof in&&memcmp(in,out,m)==0);
    assert(!encode(in,sizeof in,framed,7,&n)&&n==8);const uint8_t bad[]={ESC};
    assert(!decode_body(bad,sizeof bad,out,sizeof out,&m)&&m==4);puts("Round trip and malformed escape checks: PASS"); return 0;}
