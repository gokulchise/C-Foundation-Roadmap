#ifndef RING_H
#define RING_H
#include <stdint.h>
#include <stdbool.h>
#include <stdatomic.h>
#define RING_SIZE 8U
/* One producer, one consumer; one slot reserved to distinguish full from empty. */
typedef struct {uint32_t data[RING_SIZE];_Atomic unsigned head,tail;} Ring;
static inline void ring_init(Ring *r){atomic_init(&r->head,0U);atomic_init(&r->tail,0U);}
static inline bool ring_push(Ring *r,uint32_t v){
    unsigned h=atomic_load_explicit(&r->head,memory_order_relaxed);
    unsigned next=(h+1U)%RING_SIZE;
    if(next==atomic_load_explicit(&r->tail,memory_order_acquire))return false;
    r->data[h]=v;atomic_store_explicit(&r->head,next,memory_order_release);return true;
}
static inline bool ring_pop(Ring *r,uint32_t *out){
    if(!out)return false;
    unsigned t=atomic_load_explicit(&r->tail,memory_order_relaxed);
    if(t==atomic_load_explicit(&r->head,memory_order_acquire))return false;
    *out=r->data[t];atomic_store_explicit(&r->tail,(t+1U)%RING_SIZE,memory_order_release);return true;
}
#endif
