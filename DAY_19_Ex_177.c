/*

Exercise 177 — Bounded Byte Writer and Big-Endian Encoding

Objective: 
	Develop a bounded buffer writer for encoding 8-bit, 16-bit and 32-bit integers in big-endian format.


typedef struct
{
    uint8_t *buf;
    size_t cap;
    size_t len;

} Writer;


Explanation: 
	- Check the remaining buffer capacity before writing. 
	- Encode the most significant byte first.

*/

#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
typedef struct { uint8_t *buf; size_t cap, len; } Writer;
static bool put(Writer *w, uint32_t v, size_t n) {
    if (!w || !w->buf || n == 0 || n > 4 || w->len > w->cap || n > w->cap-w->len) return false;
    for(size_t i=0;i<n;i++) w->buf[w->len+i]=(uint8_t)(v >> (8U*(n-1U-i)));
    w->len+=n; return true;
}
static bool put_u8(Writer *w,uint8_t v){return put(w,v,1);}
static bool put_u16(Writer *w,uint16_t v){return put(w,v,2);}
static bool put_u32(Writer *w,uint32_t v){return put(w,v,4);}
int main(void){
    uint8_t b[7]={0}; Writer w={b,sizeof b,0};
    assert(put_u8(&w,0xAA)); assert(put_u16(&w,0x1234)); assert(put_u32(&w,0x89ABCDEF));
    assert(!put_u8(&w,1)); assert(w.len==7); assert(!put_u16(NULL,0));
    const uint8_t expected[]={0xAA,0x12,0x34,0x89,0xAB,0xCD,0xEF};
    for(size_t i=0;i<w.len;i++){assert(b[i]==expected[i]); printf("%02X ",(unsigned)b[i]);}
    puts("\nCapacity rejection: PASS"); return 0;
}
