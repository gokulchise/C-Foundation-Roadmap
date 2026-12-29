#ifndef FRAME_H
#define FRAME_H
#include "crc16.h"
#include <stdbool.h>
#include <string.h>
/* Frame: version(1), sequence BE(2), payload length(1), payload, CRC BE(2). */
typedef struct {uint16_t seq;const uint8_t *payload;size_t len;} Frame;
static inline bool frame_read(const uint8_t *p,size_t n,Frame *out){
    if(!p||!out||n<6||p[0]!=1U||(size_t)p[3]!=n-6) return false;
    uint16_t stored=(uint16_t)(((uint32_t)p[n-2]<<8)|p[n-1]); if(crc16(p,n-2)!=stored)return false;
    *out=(Frame){(uint16_t)(((uint32_t)p[1]<<8)|p[2]),p+4,p[3]};return true;
}
/* Nonoverlapping buffers. */
static inline size_t frame_write(uint16_t seq,const uint8_t *payload,size_t n,uint8_t *out,size_t cap){
    if((!payload&&n)||!out||n>255||cap<6||n>cap-6)return 0;
    out[0]=1;out[1]=(uint8_t)(seq>>8);out[2]=(uint8_t)seq;out[3]=(uint8_t)n;
    if(n)memcpy(out+4,payload,n);
    uint16_t crc=crc16(out,n+4);out[n+4]=(uint8_t)(crc>>8);out[n+5]=(uint8_t)crc;return n+6;
}
#endif
