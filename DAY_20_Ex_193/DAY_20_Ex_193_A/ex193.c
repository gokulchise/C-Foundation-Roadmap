#include "ring.h"
#include <stdio.h>
#include <assert.h>
#include <pthread.h>
#include <sched.h>
#define TRANSFERS 100000U
static Ring ring;
static void *producer(void *ctx){(void)ctx;for(uint32_t i=0;i<TRANSFERS;i++){while(!ring_push(&ring,i))sched_yield();}return NULL;}
static void *consumer(void *ctx){(void)ctx;for(uint32_t i=0;i<TRANSFERS;i++){uint32_t v;while(!ring_pop(&ring,&v))sched_yield();assert(v==i);}return NULL;}
int main(void){ring_init(&ring);uint32_t v=99;
    assert(!ring_pop(&ring,&v)&&v==99);for(uint32_t i=0;i<RING_SIZE-1U;i++)assert(ring_push(&ring,i));assert(!ring_push(&ring,100));
    for(uint32_t i=0;i<RING_SIZE-1U;i++){assert(ring_pop(&ring,&v)&&v==i);}assert(!ring_pop(&ring,&v));
    pthread_t p,c;assert(pthread_create(&p,NULL,producer,NULL)==0);assert(pthread_create(&c,NULL,consumer,NULL)==0);
    assert(pthread_join(p,NULL)==0);assert(pthread_join(c,NULL)==0);assert(!ring_pop(&ring,&v));
    printf("FIFO capacity: %u\n",RING_SIZE-1U);printf("Concurrent ordered transfers: %u\n",TRANSFERS);puts("Full, empty and wraparound: PASS");return 0;}
