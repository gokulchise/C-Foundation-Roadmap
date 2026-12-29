#include "platform.h"

#if TARGET_PLATFORM == PLATFORM_HOST
#include <stdio.h>
#include <inttypes.h>

static bool initialized;
static bool led_states[LED_COUNT];
static const char *const led_names[] = {
    "GREEN", "ORANGE", "RED", "BLUE"
};

static Status_t Validate(LedId_t led)
{
    if ((uintmax_t)led >= (uintmax_t)LED_COUNT)
        return STATUS_INVALID_LED;
    if (!initialized)
        return STATUS_NOT_INITIALIZED;
    return STATUS_SUCCESS;
}

Status_t Platform_Init(void)
{
    for (size_t i = 0; i < LED_COUNT; ++i)
        led_states[i] = false;
    initialized = true;
    return STATUS_SUCCESS;
}

const char *Platform_GetName(void)
{
    return "PC HOST";
}

static Status_t SetState(LedId_t led, bool state)
{
    Status_t status = Validate(led);
    if (status != STATUS_SUCCESS)
        return status;
    led_states[led] = state;
    printf("%-6s LED : %s\n", led_names[led], state ? "ON" : "OFF");
    return STATUS_SUCCESS;
}

Status_t Platform_LED_On(LedId_t led)
{
    return SetState(led, true);
}

Status_t Platform_LED_Off(LedId_t led)
{
    return SetState(led, false);
}

Status_t Platform_LED_GetState(LedId_t led, bool *state)
{
    if (state == NULL)
        return STATUS_NULL_POINTER;
    Status_t status = Validate(led);
    if (status != STATUS_SUCCESS)
        return status;
    *state = led_states[led];
    return STATUS_SUCCESS;
}

Status_t Platform_LED_Toggle(LedId_t led)
{
    bool state;
    Status_t status = Platform_LED_GetState(led, &state);
    if (status != STATUS_SUCCESS)
        return status;
    return SetState(led, !state);
}

void Platform_DelayMs(uint32_t delay_ms)
{
    if (initialized && delay_ms != 0U)
        printf("Simulated Delay: %" PRIu32 " ms\n", delay_ms);
}

void Platform_Log(const char *label, const char *value)
{
    printf("%s%s\n", label, value);
}

void Platform_Finish(void)
{
    /* Host returns to the operating system. */
}
#endif
