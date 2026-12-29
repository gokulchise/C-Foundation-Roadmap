/*

Exercise 171 — Bounded Event Subscriber Registry

Objective: 
	Develop a fixed-capacity event notification system supporting multiple callback subscribers.

Required operations: Subscribe, unsubscribe and publish.


typedef struct
{
    Callback fn;
    void *ctx;

} Slot_t;

Explanation: 
	- The event dispatcher invokes every registered callback. 
	- Duplicate subscriptions, capacity overflow, recursive publishing and subscription changes during dispatch are rejected.


*/


#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <assert.h>
#define CAPACITY 3U
typedef void (*Callback)(unsigned,void *);
typedef struct { Callback fn; void *ctx; } Slot_t;
typedef struct { Slot_t slots[CAPACITY]; bool dispatching; } Bus_t;
static bool Subscribe(Bus_t *b,Callback cb,void *ctx)
{
    if(!b||!cb||b->dispatching)return false;
    for(size_t i=0;i<CAPACITY;i++)if(b->slots[i].fn==cb&&b->slots[i].ctx==ctx)return false;
    for(size_t i=0;i<CAPACITY;i++)if(!b->slots[i].fn){b->slots[i]=(Slot_t){cb,ctx};return true;}
    return false;
}
static bool Unsubscribe(Bus_t *b,Callback cb,void *ctx)
{
    if(!b||!cb||b->dispatching)return false;
    for(size_t i=0;i<CAPACITY;i++)if(b->slots[i].fn==cb&&b->slots[i].ctx==ctx){b->slots[i]=(Slot_t){0};return true;}
    return false;
}
static bool Publish(Bus_t *b,unsigned event)
{
    if(!b||b->dispatching)return false;
    b->dispatching=true;
    for(size_t i=0;i<CAPACITY;i++)if(b->slots[i].fn)b->slots[i].fn(event,b->slots[i].ctx);
    b->dispatching=false;return true;
}
static void Count(unsigned event,void *ctx){unsigned *v=ctx;*v+=event;}
static void Reentry(unsigned event,void *ctx){Bus_t *b=ctx;assert(!Publish(b,event));assert(!Unsubscribe(b,Reentry,ctx));}
int main(void)
{
    Bus_t b={0};unsigned a=0,c=0,d=0;
    assert(Subscribe(&b,Count,&a));assert(Subscribe(&b,Count,&c));assert(Subscribe(&b,Reentry,&b));
    assert(!Subscribe(&b,Count,&d));assert(!Subscribe(&b,Count,&a));
    assert(Publish(&b,5));assert(a==5&&c==5);
    assert(Unsubscribe(&b,Count,&c));assert(Publish(&b,3));assert(a==8&&c==5);
    printf("Subscriber A=%u; B=%u\n",a,c);
    puts("Duplicate/full registry rejected; mutation during dispatch blocked\nAll checks: PASSED");
}
