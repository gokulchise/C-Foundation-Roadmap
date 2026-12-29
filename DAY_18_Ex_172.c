/*

Exercise 172 — Generic Sorting Using Comparator Callbacks

Objective: 
	Develop a reusable sorting function that supports ascending and descending sensor-data ordering through comparator callbacks.


typedef int (*Compare)(const Sample_t *,
                       const Sample_t *,
                       const void *);

Explanation: 
	- The sorting algorithm remains unchanged while the comparator controls the ordering. 
	- The implementation uses stable insertion sort and avoids arithmetic overflow during comparison.

*/

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <inttypes.h>
#include <assert.h>
typedef struct { unsigned id; int32_t value; } Sample_t;
typedef int (*Compare)(const Sample_t *,const Sample_t *,const void *);
static bool Sort(Sample_t *a,size_t count,Compare compare,const void *context)
{
    if(!compare || (count!=0U && !a))return false;
    for(size_t i=1;i<count;i++){
        Sample_t item=a[i];size_t j=i;
        while(j>0U&&compare(&a[j-1],&item,context)>0){a[j]=a[j-1];--j;}
        a[j]=item;
    }
    return true;
}
static int ByValue(const Sample_t *a,const Sample_t *b,const void *ctx)
{
    bool descending=*(const bool *)ctx;
    int order=(a->value>b->value)-(a->value<b->value);
    return descending ? -order : order;
}
static void Print(const Sample_t *a,size_t count)
{
    for(size_t i=0;i<count;i++)printf("%s%u:%" PRId32,i?", ":"",a[i].id,a[i].value);
    putchar('\n');
}
int main(void)
{
    Sample_t a[]={{1,400},{2,100},{3,400},{4,200}};
    bool descending=false;assert(Sort(a,4,ByValue,&descending));
    printf("Ascending: ");Print(a,4);assert(a[0].id==2&&a[1].id==4&&a[2].id==1&&a[3].id==3);
    descending=true;assert(Sort(a,4,ByValue,&descending));
    printf("Descending: ");Print(a,4);assert(a[0].id==1&&a[1].id==3&&a[2].id==4&&a[3].id==2);
    assert(!Sort(NULL,1,ByValue,&descending));assert(!Sort(a,4,NULL,NULL));
    assert(Sort(NULL,0,ByValue,&descending));
    Sample_t extremes[]={{1,INT32_MAX},{2,INT32_MIN}};descending=false;
    assert(Sort(extremes,2,ByValue,&descending)&&extremes[0].id==2);
    puts("Stable ordering and extreme values: PASSED\nAll checks: PASSED");
}
