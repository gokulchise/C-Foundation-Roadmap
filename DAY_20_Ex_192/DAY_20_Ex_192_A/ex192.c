#include <stdatomic.h>
#include <stdint.h>
#include <assert.h>
#include <stdio.h>
#include <pthread.h>
#define EV_A UINT32_C(1)
#define EV_B UINT32_C(2)
static _Atomic uint32_t pending;
static void post(uint32_t bits){(void)atomic_fetch_or_explicit(&pending,bits,memory_order_release);}
static uint32_t take(void){return atomic_exchange_explicit(&pending,0U,memory_order_acquire);}
static void *producer(void *ctx){uint32_t bit=*(const uint32_t *)ctx;for(unsigned i=0;i<10000;i++)post(bit);return NULL;}
int main(void){pthread_t a,b;const uint32_t bit_a=EV_A,bit_b=EV_B;atomic_init(&pending,0U);
    assert(pthread_create(&a,NULL,producer,(void *)&bit_a)==0);assert(pthread_create(&b,NULL,producer,(void *)&bit_b)==0);
    uint32_t seen=0;
    for(unsigned i=0;i<10000;i++)seen|=take();
    assert(pthread_join(a,NULL)==0);assert(pthread_join(b,NULL)==0);seen|=take();
    assert(seen==(EV_A|EV_B));assert(take()==0);
    printf("Event bits observed: 0x%02X\n",(unsigned)seen);
    printf("Atomic object lock-free on host: %s\n",atomic_is_lock_free(&pending)?"YES":"NO");
    puts("Concurrent event handoff: PASS");return 0;}
