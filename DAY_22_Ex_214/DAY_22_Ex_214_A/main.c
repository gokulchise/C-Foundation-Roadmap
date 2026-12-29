#include "parser.h"
#include "check.h"
#include <inttypes.h>
static uint32_t next(uint32_t *s){ uint32_t x=*s; x^=x<<13; x^=x>>17; x^=x<<5; *s=x; return x; }
static bool oracle(const uint8_t *p,size_t n){ if(n<3U || n>11U) return false; if(p[0]!=1U && p[0]!=2U && p[0]!=3U) return false; if((size_t)p[1]!=n-3U) return false; unsigned sum=0; for(size_t i=0;i+1U<n;++i) sum+=p[i]; return sum%256U==p[n-1U]; }
int main(void)
{
    uint32_t seed=UINT32_C(0xC0FFEE); unsigned accepted=0;
    for(unsigned t=0;t<20000U;++t){
        uint8_t p[16]; for(size_t i=0;i<sizeof p;++i) p[i]=(uint8_t)next(&seed);
        size_t n=(size_t)(next(&seed)%17U);
        if(t%10U==0U){ n=3U+(size_t)(next(&seed)%9U); p[0]=(uint8_t)(1U+next(&seed)%3U); p[1]=(uint8_t)(n-3U); unsigned sum=0; for(size_t i=0;i+1U<n;++i) sum+=p[i]; p[n-1U]=(uint8_t)sum; }
        Frame f={.type=99U,.len=99U,.data={1,2,3,4,5,6,7,8}}, before=f;
        bool ok=Parse(p,n,&f); if(ok!=oracle(p,n)){ fprintf(stderr,"Fuzz mismatch at trial %u\n",t); return EXIT_FAILURE; }
        if(ok){ ++accepted; CHECK(f.type==p[0] && f.len==p[1]); for(size_t i=0;i<f.len;++i) CHECK(f.data[i]==p[i+2U]); }
        else { CHECK(f.type==before.type && f.len==before.len); for(size_t i=0;i<8U;++i) CHECK(f.data[i]==before.data[i]); }
    }
    printf("Seed=0xC0FFEE Trials=20000 Accepted=%u\n",accepted);
    puts("Parser oracle and output preservation: PASS"); return 0;
}
