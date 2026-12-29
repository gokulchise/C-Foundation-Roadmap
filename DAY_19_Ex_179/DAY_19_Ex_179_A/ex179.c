#include "crc16.h"
#include <stdio.h>
#include <assert.h>
int main(void){const uint8_t msg[]="123456789"; size_t n=sizeof msg-1U;
    uint16_t c=crc_update(0xFFFFU,msg,3); c=crc_update(c,msg+3,2); c=crc_update(c,msg+5,n-5);
    assert(c==0x29B1U); for(size_t i=0;i<=n;i++) assert(crc_update(crc_update(0xFFFFU,msg,i),msg+i,n-i)==c);
    printf("Chunked CRC: 0x%04X\n",(unsigned)c); puts("All split positions: PASS"); return 0;}
