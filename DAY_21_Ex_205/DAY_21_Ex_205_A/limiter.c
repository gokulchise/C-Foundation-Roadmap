#include "limiter.h"
bool Limiter_Allow(Limiter *l)
{
    if(!l || !l->now || !l->interval) return false;
    uint32_t now=l->now(l->ctx);
    if(l->started && (uint32_t)(now-l->last)<l->interval) return false;
    l->started=true; l->last=now; return true;
}
