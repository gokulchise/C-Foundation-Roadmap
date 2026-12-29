#ifndef TICK_H
#define TICK_H
#include <stdint.h>
#include <stdbool.h>
#define HALF_RANGE UINT32_C(0x80000000)
/* Caller samples within one full tick revolution. */
static inline uint32_t elapsed(uint32_t now,uint32_t start){return now-start;}
/* Half-range contract: deadlines and observations differ by < 2^31 ticks. */
static inline bool reached(uint32_t now,uint32_t deadline){return (uint32_t)(now-deadline)<HALF_RANGE;}
#endif
