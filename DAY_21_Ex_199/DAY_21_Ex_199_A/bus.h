#ifndef BUS_H
#define BUS_H
#include <stdbool.h>
#include <stdint.h>
typedef struct { void *ctx; bool (*read)(void *,uint8_t,uint8_t *); bool (*write)(void *,uint8_t,uint8_t); } Bus;
bool Driver_Enable(const Bus *bus);
#endif
