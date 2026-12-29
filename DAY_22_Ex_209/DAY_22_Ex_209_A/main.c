#include "check.h"
#include <stdint.h>
static uint8_t sat_add(uint8_t a,uint8_t b)
{ if((unsigned)b>255U-(unsigned)a) return UINT8_MAX; return (uint8_t)(a+b); }
static uint8_t reference(uint8_t a,uint8_t b)
{ unsigned sum=(unsigned)a+(unsigned)b; return (uint8_t)(sum>255U?255U:sum); }
int main(void)
{
    unsigned long count=0;
    for(unsigned a=0;a<=255U;++a) for(unsigned b=0;b<=255U;++b){
        uint8_t got=sat_add((uint8_t)a,(uint8_t)b), expected=reference((uint8_t)a,(uint8_t)b);
        if(got!=expected){fprintf(stderr,"Mismatch a=%u b=%u got=%u expected=%u\n",a,b,(unsigned)got,(unsigned)expected); return EXIT_FAILURE;}
        ++count;
    }
    printf("%lu input pairs compared: PASS\n",count); return 0;
}
