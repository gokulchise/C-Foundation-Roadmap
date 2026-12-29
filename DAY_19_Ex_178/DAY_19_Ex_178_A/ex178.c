#include "crc16.h"
#include <stdio.h>
#include <assert.h>
int main(void){const uint8_t msg[]="123456789"; uint16_t c=crc16(msg,sizeof msg-1U);
    assert(c==0x29B1U); assert(crc16(NULL,0)==0xFFFFU);
    printf("CRC-16/CCITT-FALSE: 0x%04X\n",(unsigned)c); puts("Reference vector: PASS"); return 0;}
