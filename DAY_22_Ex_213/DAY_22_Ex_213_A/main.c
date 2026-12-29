#include "check.h"
#include <stdint.h>
#include <string.h>
static void sort(int *a,size_t n){ for(size_t i=1;i<n;++i){ int key=a[i]; size_t j=i; while(j>0 && a[j-1]>key){a[j]=a[j-1]; --j;} a[j]=key; } }
static uint32_t next(uint32_t *state){ uint32_t x=*state; x^=x<<13; x^=x>>17; x^=x<<5; *state=x; return x; }
int main(void)
{
    uint32_t seed=12345U;
    for(unsigned trial=0;trial<1000U;++trial){
        int a[16],b[16],original[16]; unsigned counts[21]={0}, after[21]={0}; size_t n=(size_t)(next(&seed)%17U);
        for(size_t i=0;i<n;++i){ original[i]=(int)(next(&seed)%21U)-10; a[i]=original[i]; ++counts[original[i]+10]; }
        for(size_t i=0;i<n;++i) b[i]=original[n-1U-i];
        sort(a,n); sort(b,n);
        for(size_t i=0;i<n;++i){ CHECK(a[i]>=-10 && a[i]<=10); ++after[a[i]+10]; CHECK(a[i]==b[i]); if(i) CHECK(a[i-1]<=a[i]); }
        for(size_t i=0;i<21U;++i) CHECK(counts[i]==after[i]);
        sort(a,n); for(size_t i=0;i<n;++i) CHECK(a[i]==b[i]);
    }
    puts("1000 arrays: ordering, permutation, reversal, idempotence PASS"); return 0;
}
