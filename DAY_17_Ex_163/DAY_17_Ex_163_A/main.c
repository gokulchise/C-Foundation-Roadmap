#include "platform.h"

#define CHECK(condition) do {                           \
    if (!(condition)) {                                 \
        Platform_Log("FAIL: ", #condition);             \
        Platform_Finish();                              \
        return 1;                                       \
    }                                                   \
} while (0)

int main(void)
{
    bool state = true;
    Platform_Log("--- Platform Abstraction ---", "");
    Platform_Log("Target Platform: ", Platform_GetName());

    CHECK(Platform_LED_On(LED_GREEN) == STATUS_NOT_INITIALIZED);
    CHECK(Platform_LED_Off(LED_GREEN) == STATUS_NOT_INITIALIZED);
    CHECK(Platform_LED_Toggle(LED_GREEN) == STATUS_NOT_INITIALIZED);
    CHECK(Platform_LED_GetState(LED_GREEN, &state) == STATUS_NOT_INITIALIZED);
    CHECK(state);

    CHECK(Platform_Init() == STATUS_SUCCESS);
    Platform_Log("Platform Initialization: ", "SUCCESS");

    Platform_Log("\n--- All LEDs ON ---", "");
    for (int i = 0; i < LED_COUNT; ++i) {
        LedId_t led = (LedId_t)i;
        CHECK(Platform_LED_GetState(led, &state) == STATUS_SUCCESS);
        CHECK(!state);
        CHECK(Platform_LED_On(led) == STATUS_SUCCESS);
        CHECK(Platform_LED_GetState(led, &state) == STATUS_SUCCESS);
        CHECK(state);
    }
    Platform_DelayMs(1000U);

    Platform_Log("\n--- All LEDs OFF ---", "");
    for (int i = 0; i < LED_COUNT; ++i) {
        LedId_t led = (LedId_t)i;
        CHECK(Platform_LED_Off(led) == STATUS_SUCCESS);
        CHECK(Platform_LED_GetState(led, &state) == STATUS_SUCCESS);
        CHECK(!state);
    }
    Platform_DelayMs(500U);

    Platform_Log("\n--- Toggle Test ---", "");
    CHECK(Platform_LED_Toggle(LED_GREEN) == STATUS_SUCCESS);
    CHECK(Platform_LED_GetState(LED_GREEN, &state) == STATUS_SUCCESS);
    CHECK(state);
    Platform_DelayMs(500U);
    CHECK(Platform_LED_Toggle(LED_GREEN) == STATUS_SUCCESS);
    CHECK(Platform_LED_GetState(LED_GREEN, &state) == STATUS_SUCCESS);
    CHECK(!state);

    Platform_Log("\n--- Validation ---", "");
    state = true;
    CHECK(Platform_LED_On(LED_COUNT) == STATUS_INVALID_LED);
    CHECK(Platform_LED_Off(LED_COUNT) == STATUS_INVALID_LED);
    CHECK(Platform_LED_Toggle(LED_COUNT) == STATUS_INVALID_LED);
    CHECK(Platform_LED_GetState(LED_COUNT, &state) == STATUS_INVALID_LED);
    CHECK(Platform_LED_GetState((LedId_t)-1, &state) == STATUS_INVALID_LED);
    CHECK(state); /* Invalid calls preserve output. */
    Platform_Log("Invalid LED  : ", "INVALID_LED");
    CHECK(Platform_LED_GetState(LED_GREEN, NULL) == STATUS_NULL_POINTER);
    Platform_Log("NULL Pointer : ", "NULL_POINTER");
    CHECK(Platform_LED_GetState(LED_GREEN, &state) == STATUS_SUCCESS);
    CHECK(!state);
    Platform_DelayMs(0U);

    Platform_Log("All included checks: ", "PASSED");
    Platform_Log("Platform Abstraction Status: ", "COMPLETED");
    Platform_Finish();
    return 0;
}
