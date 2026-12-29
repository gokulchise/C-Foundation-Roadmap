#include "app.h"
#include "driver.h"
#include "logger.h"
#include <stdio.h>
#include <inttypes.h>
static Fault_t fault;
void App_Init(void)
{
    RELAY_Init(); ALARM_Init(); fault = FAULT_NONE;
    LOG("Initialized; outputs safe");
}
#if FEATURE_SENSOR
void App_Step(int32_t temperature)
{
#if FEATURE_PROTECTION
    if (temperature > TEMP_LIMIT) fault = FAULT_OVERTEMP;
#endif
    RELAY_Set(fault == FAULT_NONE);
    ALARM_Set(fault != FAULT_NONE);
    LOG("Temperature=%" PRId32 "; fault=%s", temperature, Fault_Name(fault));
#if FEATURE_TELEMETRY
    printf("[TX] temp=%" PRId32 ",fault=%u,relay=%u,alarm=%u\n", temperature, (unsigned)fault, (unsigned)RELAY_Get(), (unsigned)ALARM_Get());
#endif
    (void)temperature;
}
#endif
Fault_t App_GetFault(void) { return fault; }
