#ifndef PERIODIC_H
#define PERIODIC_H
#include "tick.h"
#include <stddef.h>
typedef struct {uint32_t anchor,period;} Periodic;
/* Return number of periods due; preserve phase and coalesce missed periods. */
static inline uint32_t periodic_poll(Periodic *p,uint32_t now){
    if(!p||!p->period)return 0;
    uint32_t n=elapsed(now,p->anchor)/p->period;
    p->anchor+=n*p->period;return n;
}
#endif
