#include "tlv.h"
#include <stdio.h>
#include <assert.h>
int main(void){const uint8_t b[]={1,2,0x12,0x34,2,1,7}; Iter it={b,sizeof b,0}; Item x;
    assert(tlv_next(&it,&x)==TLV_OK); assert(x.type==1&&x.len==2&&x.value[1]==0x34);
    printf("Type=%u Length=%u\n",(unsigned)x.type,(unsigned)x.len);
    assert(tlv_next(&it,&x)==TLV_OK); assert(x.type==2&&x.value[0]==7);
    printf("Type=%u Length=%u\n",(unsigned)x.type,(unsigned)x.len); assert(tlv_next(&it,&x)==TLV_END);
    Iter bad={b,3,0}; assert(tlv_next(&bad,&x)==TLV_BAD); assert(bad.pos==0&&x.type==2);
    puts("Truncated TLV rejected: PASS"); return 0;}
