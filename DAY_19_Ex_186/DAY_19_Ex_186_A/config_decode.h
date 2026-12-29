#ifndef CONFIG_DECODE_H
#define CONFIG_DECODE_H
#include "tlv.h"
#include <stdbool.h>
typedef struct {uint16_t interval; uint8_t enabled;} Config;
/* Exactly one interval and enable field; reject unknown/duplicate fields. */
static inline bool config_decode(const uint8_t *b,size_t n,Config *out){
    if(!out) return false;
    Config tmp={0,0}; unsigned seen=0; Iter it={b,n,0}; Item x; TlvResult r;
    while((r=tlv_next(&it,&x))==TLV_OK){
        if(x.type==1 && x.len==2 && !(seen&1U)){
            tmp.interval=(uint16_t)(((uint32_t)x.value[0]<<8)|x.value[1]);
            if(tmp.interval<10U||tmp.interval>10000U) return false;
            seen|=1U;
        } else if(x.type==2&&x.len==1&&!(seen&2U)&&x.value[0]<=1U){tmp.enabled=x.value[0];seen|=2U;}
        else return false;
    }
    if(r!=TLV_END||seen!=3U) return false;
    *out=tmp; return true;
}
#endif
