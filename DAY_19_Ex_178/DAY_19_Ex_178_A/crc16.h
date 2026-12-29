#ifndef CRC16_H
#define CRC16_H
#include <stdint.h>
#include <stddef.h>
/* CCITT-FALSE: poly 0x1021, init 0xFFFF, refin/refout false, xorout 0. */
static inline uint16_t crc_update(uint16_t crc,const uint8_t *p,size_t n){
    for(size_t i=0;i<n;i++){
        crc=(uint16_t)(crc ^ ((uint32_t)p[i]<<8));
        for(unsigned j=0;j<8;j++) crc=(uint16_t)(((uint32_t)crc<<1)^((crc&0x8000U)?0x1021U:0U));
    } return crc;
}
static inline uint16_t crc16(const uint8_t *p,size_t n){return crc_update(0xFFFFU,p,n);}
#endif
