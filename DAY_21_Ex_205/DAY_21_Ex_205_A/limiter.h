#ifndef LIMITER_H
#define LIMITER_H
#include <stdbool.h>
#include <stdint.h>
typedef uint32_t (*Clock)(void *);
typedef struct { Clock now; void *ctx; uint32_t interval,last; bool started; } Limiter;
bool Limiter_Allow(Limiter *l);
#endif
