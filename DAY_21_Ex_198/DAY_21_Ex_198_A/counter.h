#ifndef COUNTER_H
#define COUNTER_H
#include <stdbool.h>
#include <stdint.h>
typedef struct Counter Counter;
Counter *Counter_Open(void);
bool Counter_Add(Counter *c, uint32_t delta);
bool Counter_Read(const Counter *c, uint32_t *out);
bool Counter_Close(Counter *c);
#endif
