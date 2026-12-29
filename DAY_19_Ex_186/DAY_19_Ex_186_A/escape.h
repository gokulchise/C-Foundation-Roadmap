#ifndef ESCAPE_H
#define ESCAPE_H
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#define FLAG 0x7EU
#define ESC 0x7DU
/* Distinct input/output buffers required. Encoded frame includes flags. */
static inline bool encode(const uint8_t *in,size_t n,uint8_t *out,size_t cap,size_t *used){
    if((!in&&n)||!out||!used||cap<2) return false;
    size_t need=2; for(size_t i=0;i<n;i++){size_t k=(in[i]==FLAG||in[i]==ESC)?2U:1U;if(k>cap-need)return false;need+=k;}
    size_t j=0;out[j++]=FLAG;
    for(size_t i=0;i<n;i++){if(in[i]==FLAG||in[i]==ESC){out[j++]=ESC;out[j++]=(uint8_t)(in[i]^0x20U);}else out[j++]=in[i];}
    out[j++]=FLAG;*used=j;return true;
}
/* Decode body between delimiters. Validation pass prevents partial writes. */
static inline bool decode_body(const uint8_t *in,size_t n,uint8_t *out,size_t cap,size_t *used){
    if((!in&&n)||!out||!used)return false;
    size_t count=0; for(size_t i=0;i<n;i++){if(in[i]==FLAG)return false;if(in[i]==ESC){if(++i==n||(in[i]!=0x5EU&&in[i]!=0x5DU))return false;}if(count==cap)return false;count++;}
    size_t j=0; for(size_t i=0;i<n;i++){uint8_t x=in[i];if(x==ESC)x=(uint8_t)(in[++i]^0x20U);out[j++]=x;}*used=j;return true;
}
#endif
