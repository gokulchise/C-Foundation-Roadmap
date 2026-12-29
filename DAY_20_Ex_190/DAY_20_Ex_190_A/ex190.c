#include <stdbool.h>
#include <stdio.h>
#include <assert.h>
typedef enum {NO_EDGE,RISING,FALLING} Edge;
typedef struct {bool initialized,previous;} Detector;
static Edge update(Detector *d,bool sample){
    if(!d->initialized){d->initialized=true;d->previous=sample;return NO_EDGE;}
    Edge e=sample==d->previous?NO_EDGE:(sample?RISING:FALLING);
    d->previous=sample;return e;
}
int main(void){Detector d={0};const bool samples[]={true,true,false,false,true};const Edge expected[]={NO_EDGE,NO_EDGE,FALLING,NO_EDGE,RISING};
    const char *const names[]={"NONE","RISING","FALLING"};
    for(size_t i=0;i<sizeof samples/sizeof samples[0];i++){Edge e=update(&d,samples[i]);assert(e==expected[i]);printf("Sample %u: %s\n",(unsigned)samples[i],names[e]);}
    puts("No artificial startup edge: PASS");return 0;}
