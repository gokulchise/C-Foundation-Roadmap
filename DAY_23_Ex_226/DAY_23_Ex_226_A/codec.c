#include "codec.h"
static uint8_t checksum(const uint8_t *b)
{
    return (uint8_t)(b[0]^b[1]^b[2]^b[3]);
}
bool Encode(uint8_t id,uint16_t value,uint8_t *out,size_t cap)
{
    if(!out||cap<5)return false;
    out[0]=0xAA;
    out[1]=id;
    out[2]=(uint8_t)(value>>8);
    out[3]=(uint8_t)value;
    out[4]=checksum(out);
    return true;
}
bool Decode(const uint8_t *in,size_t n,uint8_t *id,uint16_t *value)
{
    if(!in||!id||!value||n!=5||in[0]!=0xAA||in[4]!=checksum(in))return false;
    uint8_t i=in[1];
    uint16_t v=(uint16_t)(((uint16_t)in[2]<<8)|in[3]);
    *id=i;
    *value=v;
    return true;
}
