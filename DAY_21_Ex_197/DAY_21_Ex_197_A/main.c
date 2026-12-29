#include "sensor.h"
#include "check.h"
int main(void)
{
    uint16_t mv = 999U;
    CHECK(Sensor_ToMillivolts(2048U, &mv) && mv == 1650U);
    printf("ADC 2048 -> %u mV\n", (unsigned)mv);
    CHECK(!Sensor_ToMillivolts(4096U, &mv) && mv == 1650U);
    CHECK(!Sensor_ToMillivolts(0U, NULL));
    CHECK(Sensor_ToMillivolts(0U, &mv) && mv == 0U);
    CHECK(Sensor_ToMillivolts(4095U, &mv) && mv == 3300U);
    puts("API boundaries: PASS");
    return 0;
}
