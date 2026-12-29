#ifndef DRIVER_H
#define DRIVER_H
#include "config.h"
#include <stdbool.h>
#include <stdint.h>
#define DECLARE(n,p,a) void n##_Init(void); void n##_Set(bool on); bool n##_Get(void);
DEVICE_LIST(DECLARE)
#undef DECLARE
uint32_t Driver_ReadRegister(void);
#endif
