/*

Exercise 165: 
	Macro-Based Function and Driver Generation
Difficulty: 
	Advanced
Concepts: 
	Function-generating macros, token pasting (##), stringification (#), reusable driver APIs and compile-time validation.

1. Objective
	Develop a reusable GPIO driver generation system that automatically generates independent driver functions for multiple digital output devices using a common macro template.

	Avoid manually writing repetitive driver functions for every device.


*/

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <inttypes.h>
#include <string.h>
#include <stdlib.h>

static volatile uint32_t GPIOA_ODR, GPIOB_ODR, GPIOD_ODR;
#ifndef TEST_PIN
#define TEST_PIN 3U
#endif
#ifndef TEST_ACTIVE
#define TEST_ACTIVE 0U
#endif
#define DEVICE_LIST(X) \
    X(LED_GREEN, GPIOD_ODR, 12U, 1U) \
    X(LED_RED,   GPIOD_ODR, 14U, 1U) \
    X(RELAY,     GPIOA_ODR,  5U, 1U) \
    X(BUZZER,    GPIOB_ODR, TEST_PIN, TEST_ACTIVE)
#define PIN_MASK(pin) (UINT32_C(1) << (pin))
#define GENERATE_DRIVER(name, reg, pin, active) \
    _Static_assert((uintmax_t)(pin) < 32U, "Invalid pin: " #name); \
    _Static_assert((active) == 0U || (active) == 1U, "Invalid active level: " #name); \
    void name##_On(void) { \
        if (active) (reg) |= PIN_MASK(pin); \
        else (reg) &= ~PIN_MASK(pin); \
    } \
    void name##_Off(void) { \
        if (active) (reg) &= ~PIN_MASK(pin); \
        else (reg) |= PIN_MASK(pin); \
    } \
    void name##_Init(void) { name##_Off(); } \
    void name##_Toggle(void) { (reg) ^= PIN_MASK(pin); } \
    bool name##_GetState(void) { \
        return (((reg) & PIN_MASK(pin)) != 0U) == ((active) != 0U); \
    } \
    const char *name##_GetName(void) { return #name; }
DEVICE_LIST(GENERATE_DRIVER)
#undef GENERATE_DRIVER
#define COUNT_DEVICE(n,r,p,a) + 1U
enum { DEVICE_COUNT = 0U DEVICE_LIST(COUNT_DEVICE) };
#undef COUNT_DEVICE
#define CHECK(c) do { if (!(c)) { fprintf(stderr, "FAIL: %s\n", #c); exit(EXIT_FAILURE); } } while (0)
static void PrintStates(void)
{
#define PRINT_STATE(n,r,p,a) printf("%-10s: %s\n", n##_GetName(), n##_GetState() ? "ON" : "OFF");
    DEVICE_LIST(PRINT_STATE)
#undef PRINT_STATE
    printf("GPIOA_ODR : 0x%08" PRIX32 "\nGPIOB_ODR : 0x%08" PRIX32 "\nGPIOD_ODR : 0x%08" PRIX32 "\n", GPIOA_ODR, GPIOB_ODR, GPIOD_ODR);
}
int main(void)
{
    puts("--- Macro-Based Function and Driver Generation ---");
    puts("\n--- Generated Drivers ---");
#define AVAILABLE(n,r,p,a) printf("%-10s: AVAILABLE\n", n##_GetName());
    DEVICE_LIST(AVAILABLE)
#undef AVAILABLE
    printf("Total Devices: %u\nTotal Functions: %u\n", (unsigned)DEVICE_COUNT, (unsigned)DEVICE_COUNT * 6U);
    puts("\n--- Device Initialization ---");
#define INIT(n,r,p,a) n##_Init(); CHECK(!n##_GetState());
    DEVICE_LIST(INIT)
#undef INIT
    PrintStates();
    puts("\n--- Turn ON All Devices ---");
#define ON(n,r,p,a) n##_On(); CHECK(n##_GetState());
    DEVICE_LIST(ON)
#undef ON
    CHECK(GPIOA_ODR == 0x20U && GPIOB_ODR == 0U && GPIOD_ODR == 0x5000U);
    PrintStates();
    puts("\n--- Device Modification ---");
    LED_GREEN_Toggle(); CHECK(LED_RED_GetState());
    LED_RED_Off(); RELAY_Off(); BUZZER_Off();
    CHECK(GPIOA_ODR == 0U && GPIOB_ODR == 8U && GPIOD_ODR == 0U);
    PrintStates();
    /* Exercise every generated API; check preservation of other bits. */
#define TEST(n,r,p,a) do { \
    uint32_t before = (r); \
    n##_On(); CHECK(n##_GetState()); \
    n##_Toggle(); CHECK(!n##_GetState()); \
    n##_Toggle(); CHECK(n##_GetState()); \
    n##_Init(); CHECK(!n##_GetState()); \
    CHECK(((r) & ~PIN_MASK(p)) == (before & ~PIN_MASK(p))); \
    CHECK(strcmp(n##_GetName(), #n) == 0); \
} while (0);
    GPIOA_ODR |= 1U; GPIOB_ODR |= 1U; GPIOD_ODR |= 1U;
    DEVICE_LIST(TEST)
#undef TEST
    puts("\nAll included checks: PASSED\nDriver Generation Status: COMPLETED");
    return EXIT_SUCCESS;
}
