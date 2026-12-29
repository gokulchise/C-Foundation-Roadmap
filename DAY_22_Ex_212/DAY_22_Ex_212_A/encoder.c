#include "encoder.h"
bool Encode(uint16_t value,uint8_t *out,size_t cap,size_t *written)
{
    if(!out || !written || cap<4U) return false;
    uint8_t high=(uint8_t)(value>>8),low=(uint8_t)value;
    out[0]=0xAAU; out[1]=high; out[2]=low; out[3]=(uint8_t)(0xAAU^high^low);
    *written=4U; return true;
}
