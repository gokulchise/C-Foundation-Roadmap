#include "check.h"
#include <stdint.h>
static int16_t clamp(int16_t v){ if(v<-400) return -400; if(v>1250) return 1250; return v; }
int main(void)
{
    static const struct { int16_t input,expected; } cases[]={
        {INT16_MIN,-400},{-401,-400},{-400,-400},{-399,-399},{0,0},
        {1249,1249},{1250,1250},{1251,1250},{INT16_MAX,1250}
    };
    for(size_t i=0;i<sizeof cases/sizeof cases[0];++i){
        if(clamp(cases[i].input)!=cases[i].expected){ fprintf(stderr,"Case %zu: input=%d expected=%d\n",i,(int)cases[i].input,(int)cases[i].expected); return EXIT_FAILURE; }
    }
    printf("%zu boundary-value cases: PASS\n",sizeof cases/sizeof cases[0]); return 0;
}
