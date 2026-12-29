#ifndef PLATFORM_H
#define PLATFORM_H

#include "config.h"
#include "common.h"

Status_t Platform_Init(void);
const char *Platform_GetName(void);
Status_t Platform_LED_On(LedId_t led);
Status_t Platform_LED_Off(LedId_t led);
Status_t Platform_LED_Toggle(LedId_t led);
Status_t Platform_LED_GetState(LedId_t led, bool *state);
void Platform_DelayMs(uint32_t delay_ms);

/* Optional application diagnostics and completion. */
void Platform_Log(const char *label, const char *value);
void Platform_Finish(void);

#endif
