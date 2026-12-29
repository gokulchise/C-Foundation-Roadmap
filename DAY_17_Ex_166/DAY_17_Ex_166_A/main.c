#include "app.h"
#include "driver.h"
#include "logger.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { fprintf(stderr,"FAIL: %s\n",#c); return EXIT_FAILURE; } } while (0)
int main(void)
{
    puts("--- Configurable Industrial Firmware ---");
    printf("SENSOR=%d PROTECTION=%d UART=%d LOGGING=%d TELEMETRY=%d\n", FEATURE_SENSOR, FEATURE_PROTECTION, FEATURE_UART, FEATURE_LOGGING, FEATURE_TELEMETRY);
    App_Init();
    CHECK(!RELAY_Get() && !ALARM_Get() && Driver_ReadRegister()==8U);
    CHECK(strcmp(Fault_Name((Fault_t)99), "Unknown fault")==0);
    int counter=0;
    LOG("Evaluation test: %d",counter++);
    CHECK(counter==FEATURE_LOGGING);
#if FEATURE_SENSOR
    App_Step(365); CHECK(RELAY_Get() && !ALARM_Get());
    App_Step(850);
#if FEATURE_PROTECTION
    CHECK(App_GetFault()==FAULT_OVERTEMP && !RELAY_Get() && ALARM_Get());
    App_Step(400); CHECK(!RELAY_Get() && ALARM_Get());
    puts("Fault latch: ACTIVE; relay OFF; alarm ON");
#else
    CHECK(App_GetFault()==FAULT_NONE && RELAY_Get() && !ALARM_Get());
    App_Step(400); puts("Protection disabled in this build");
#endif
#else
    puts("Sensor disabled; outputs remain inactive");
    CHECK(!RELAY_Get() && !ALARM_Get());
#endif
    App_Init(); CHECK(App_GetFault()==FAULT_NONE && !RELAY_Get() && !ALARM_Get());
    puts("All included checks: PASSED");
    return EXIT_SUCCESS;
}
