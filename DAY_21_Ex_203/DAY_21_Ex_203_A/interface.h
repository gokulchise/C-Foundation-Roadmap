#ifndef INTERFACE_H
#define INTERFACE_H
#include <stdbool.h>
#include <stdint.h>
#define ABI_VERSION 1U
#define CAP_READ UINT32_C(1)
#define CAP_WRITE UINT32_C(2)
typedef struct { unsigned version; uint32_t caps; bool (*read)(void *,uint16_t *); bool (*write)(void *,uint16_t); } Ops;
bool Interface_Check(const Ops *ops,uint32_t required);
#endif
