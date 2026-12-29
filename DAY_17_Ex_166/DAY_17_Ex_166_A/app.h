#ifndef APP_H
#define APP_H
#include "fault.h"
#include <stdint.h>
void App_Init(void);
#if FEATURE_SENSOR
void App_Step(int32_t temperature);
#endif
Fault_t App_GetFault(void);
#endif
