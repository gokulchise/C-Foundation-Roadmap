/*

Exercise 174 — Asynchronous Transaction Completion Callbacks

Objective: 
	Simulate an asynchronous peripheral transaction with completion, timeout, communication failure and cancellation callbacks.


typedef void (*Completion)(Result_t status,
                           uint16_t value,
                           void *context);

Explanation: 
	- The application submits a request and continues execution. 
	- When the transaction finishes, the registered callback receives its result. 
	- The pending request is cleared before invoking the callback.


*/

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <assert.h>
typedef enum { RESULT_OK,RESULT_IO_ERROR,RESULT_TIMEOUT,RESULT_CANCELLED } Result_t;
typedef void (*Completion)(Result_t,uint16_t,void *);
typedef struct { Completion cb;void *ctx;uint32_t start,timeout; } Request_t;
static bool Submit(Request_t *r,uint32_t now,uint32_t timeout,Completion cb,void *ctx)
{
    if(!r||r->cb||!cb||timeout==0U||timeout>INT32_MAX)return false;
    *r=(Request_t){cb,ctx,now,timeout};return true;
}
static bool Finish(Request_t *r,Result_t status,uint16_t value)
{
    if(!r||!r->cb)return false;
    Completion cb=r->cb;void *ctx=r->ctx;
    *r=(Request_t){0}; /* Release before callback, permitting a new request. */
    cb(status,status==RESULT_OK?value:0U,ctx);return true;
}
static bool Poll(Request_t *r,uint32_t now,bool ready,bool ok,uint16_t value)
{
    if(!r||!r->cb)return false;
    if((uint32_t)(now-r->start)>=r->timeout)return Finish(r,RESULT_TIMEOUT,0);
    if(ready)return Finish(r,ok?RESULT_OK:RESULT_IO_ERROR,value);
    return false;
}
static bool Cancel(Request_t *r){return Finish(r,RESULT_CANCELLED,0);}
typedef struct { unsigned calls;Result_t last;uint16_t value; } Report_t;
static void Done(Result_t status,uint16_t value,void *ctx)
{
    Report_t *p=ctx;++p->calls;p->last=status;p->value=value;
    static const char *const names[]={"OK","IO_ERROR","TIMEOUT","CANCELLED"};
    printf("Completion: %s, value=%u\n",names[status],(unsigned)value);
}
int main(void)
{
    Request_t r={0};Report_t p={0};
    assert(Submit(&r,100,10,Done,&p));assert(!Submit(&r,100,10,Done,&p));
    assert(!Poll(&r,101,false,false,0));assert(Poll(&r,102,true,true,3500));assert(p.calls==1&&p.last==RESULT_OK&&p.value==3500);
    assert(!Poll(&r,103,true,true,3500));
    assert(Submit(&r,110,5,Done,&p));assert(Poll(&r,115,true,true,99));assert(p.last==RESULT_TIMEOUT&&p.value==0);
    assert(Submit(&r,120,10,Done,&p));assert(Cancel(&r));assert(!Cancel(&r)&&p.last==RESULT_CANCELLED);
    assert(Submit(&r,130,10,Done,&p));assert(Poll(&r,131,true,false,99));assert(p.calls==4&&p.last==RESULT_IO_ERROR);
    puts("Exactly one completion per request: PASSED\nAll checks: PASSED");
}
