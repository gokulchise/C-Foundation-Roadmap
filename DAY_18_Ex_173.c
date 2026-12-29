/*

Exercise 173 — Software Timer Scheduler Using Callbacks

Objective: 
	Develop a non-blocking, fixed-capacity software timer scheduler with independent expiration callbacks.


typedef struct
{
    TimerCallback cb;
    void *ctx;
    uint32_t start;
    uint32_t delay;

} Timer_t;

Explanation: 
	Unsigned tick subtraction supports timer expiration across counter rollover.
	
if ((uint32_t)(now - start) >= delay)
{
    // Execute callback 
}


*/

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <assert.h>
#define CAPACITY 2U
typedef void (*TimerCallback)(void *);
typedef struct { TimerCallback cb;void *ctx;uint32_t start,delay; } Timer_t;
typedef struct { Timer_t slots[CAPACITY]; bool polling; } Scheduler_t;
static bool Schedule(Scheduler_t *s,uint32_t now,uint32_t delay,TimerCallback cb,void *ctx)
{
    if(!s||!cb||delay==0U||delay>INT32_MAX||s->polling)return false;
    for(size_t i=0;i<CAPACITY;i++)if(!s->slots[i].cb){s->slots[i]=(Timer_t){cb,ctx,now,delay};return true;}
    return false;
}
static bool Poll(Scheduler_t *s,uint32_t now)
{
    if(!s||s->polling)return false;
    s->polling=true;
    for(size_t i=0;i<CAPACITY;i++){
        Timer_t t=s->slots[i];
        if(t.cb&&(uint32_t)(now-t.start)>=t.delay){s->slots[i]=(Timer_t){0};t.cb(t.ctx);}
    }
    s->polling=false;return true;
}
static void Fired(void *ctx){unsigned *n=ctx;++*n;}
int main(void)
{
    Scheduler_t s={0};unsigned a=0,b=0;
    uint32_t start=UINT32_MAX-5U;
    assert(!Schedule(&s,start,0,Fired,&a));
    assert(Schedule(&s,start,5,Fired,&a));assert(Schedule(&s,start,10,Fired,&b));
    assert(!Schedule(&s,start,1,Fired,&b));
    assert(Poll(&s,UINT32_MAX-1U)&&a==0&&b==0);
    assert(Poll(&s,UINT32_MAX)&&a==1&&b==0);puts("Timer A fired before wrap");
    assert(Poll(&s,3U)&&a==1&&b==0);
    assert(Poll(&s,4U)&&a==1&&b==1);puts("Timer B fired after wrap");
    assert(Poll(&s,5U)&&a==1&&b==1);
    assert(Schedule(&s,5U,1U,Fired,&a));assert(Poll(&s,6U)&&a==2);
    puts("One-shot, wraparound and capacity tests: PASSED\nAll checks: PASSED");
}
