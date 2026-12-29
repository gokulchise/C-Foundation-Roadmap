#ifndef COLLECTOR_H
#define COLLECTOR_H
#include "escape.h"
#define COLLECT_CAP 128U
typedef struct {uint8_t buf[COLLECT_CAP];size_t len;bool active,drop;} Collector;
typedef void (*FrameCallback)(const uint8_t *,size_t,void *);
/* Synchronous callback; collector is not reentrant. */
static inline void collect(Collector *c,uint8_t b,FrameCallback cb,void *ctx){
    if(b==FLAG){if(c->active&&!c->drop&&c->len&&cb)cb(c->buf,c->len,ctx);c->active=true;c->drop=false;c->len=0;return;}
    if(!c->active||c->drop)return;
    if(c->len==sizeof c->buf){c->drop=true;c->len=0;return;}c->buf[c->len++]=b;
}
#endif
