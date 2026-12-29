/*

Exercise 175 — Deferred Callback Execution Queue

Objective: 
	Implement a bounded FIFO queue that stores callback functions, context pointers and event data for later execution.


typedef struct
{
    WorkFn fn;
    void *ctx;
    unsigned value;

} Work_t;

Explanation: 
	- Event generation and event processing are separated. 
	- The application queues work and executes callbacks later through ProcessOne().


*/


#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <assert.h>
#define CAPACITY 3U
typedef void (*WorkFn)(void *,unsigned);
typedef struct { WorkFn fn;void *ctx;unsigned value; } Work_t;
typedef struct { Work_t items[CAPACITY];size_t head,tail,count;bool running; } Queue_t;
static bool Enqueue(Queue_t *q,WorkFn fn,void *ctx,unsigned value)
{
    if(!q||!fn||q->count==CAPACITY)return false;
    q->items[q->tail]=(Work_t){fn,ctx,value};q->tail=(q->tail+1U)%CAPACITY;++q->count;return true;
}
static bool ProcessOne(Queue_t *q)
{
    if(!q||q->count==0U||q->running)return false;
    Work_t work=q->items[q->head];q->head=(q->head+1U)%CAPACITY;--q->count;
    q->running=true;work.fn(work.ctx,work.value);q->running=false;return true;
}
typedef struct { unsigned values[4];size_t count; } Trace_t;
static void Record(void *ctx,unsigned value)
{
    Trace_t *t=ctx;assert(t->count<4);t->values[t->count++]=value;printf("Processed event: %u\n",value);
}
int main(void)
{
    Queue_t q={0};Trace_t t={0};
    assert(!ProcessOne(&q));assert(!Enqueue(&q,NULL,&t,0));
    assert(Enqueue(&q,Record,&t,10));assert(Enqueue(&q,Record,&t,20));assert(Enqueue(&q,Record,&t,30));
    assert(t.count==0);assert(!Enqueue(&q,Record,&t,40));puts("Queue full: rejected");
    assert(ProcessOne(&q));assert(Enqueue(&q,Record,&t,40));
    while(ProcessOne(&q)){}
    assert(t.count==4&&t.values[0]==10&&t.values[1]==20&&t.values[2]==30&&t.values[3]==40&&q.count==0);
    puts("FIFO order and wraparound: PASSED\nAll checks: PASSED");
}
