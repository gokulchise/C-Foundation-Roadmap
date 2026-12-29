#ifndef TRANSACTION_H
#define TRANSACTION_H
#include "tick.h"
#include <stddef.h>
typedef enum {IDLE,BUSY,DONE,TIMEOUT,IO_ERROR} TxState;
typedef struct {TxState state;uint32_t deadline;uint16_t result;} Transaction;
static inline bool tx_start(Transaction *t,uint32_t now,uint32_t delay){
    if(!t||t->state==BUSY||delay==0||delay>=HALF_RANGE)return false;
    t->deadline=now+delay;t->state=BUSY;return true;
}
/* Deadline wins at equality; completion must be observed before expiry. */
static inline TxState tx_poll(Transaction *t,uint32_t now,bool ready,bool success,uint16_t value){
    if(t->state!=BUSY)return t->state;
    if(reached(now,t->deadline))t->state=TIMEOUT;
    else if(ready){if(success){t->result=value;t->state=DONE;}else t->state=IO_ERROR;}
    return t->state;
}
#endif
