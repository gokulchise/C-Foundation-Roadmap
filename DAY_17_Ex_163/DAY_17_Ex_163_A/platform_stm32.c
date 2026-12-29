#include "platform.h"

#if TARGET_PLATFORM == PLATFORM_STM32
#include "stm32f4xx.h"

#define LED_PIN_MASK  (UINT32_C(0xF) << 12U)
#define LED_MODE_MASK UINT32_C(0xFF000000)
#define LED_MODE_OUT  UINT32_C(0x55000000)

static bool initialized;
static uint32_t ticks_per_ms;
static const uint8_t led_pins[] = {12U, 13U, 14U, 15U};
_Static_assert(sizeof(led_pins) / sizeof(led_pins[0]) == LED_COUNT,
               "LED mapping mismatch");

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
    initialized = false;
    SystemCoreClockUpdate();
    /* Round up to a whole number of core-clock ticks. */
    ticks_per_ms = SystemCoreClock / 1000U
                 + (SystemCoreClock % 1000U != 0U);
    if (ticks_per_ms < 2U ||
        ticks_per_ms > SysTick_LOAD_RELOAD_Msk + 1U)
        return STATUS_NOT_INITIALIZED;

    RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN;
    (void)RCC->AHB1ENR; /* Clock-enable readback. */

    GPIOD->BSRR = LED_PIN_MASK << 16U;
    GPIOD->OTYPER &= ~LED_PIN_MASK;   /* Push-pull. */
    GPIOD->OSPEEDR &= ~LED_MODE_MASK; /* Low speed. */
    GPIOD->PUPDR &= ~LED_MODE_MASK;   /* No pulls. */
    GPIOD->MODER = (GPIOD->MODER & ~LED_MODE_MASK) | LED_MODE_OUT;

    /* This bare-metal application exclusively owns SysTick. */
    SysTick->CTRL = 0U;
    SysTick->VAL = 0U;
    initialized = true;
    return STATUS_SUCCESS;
}

const char *Platform_GetName(void)
{
    return "STM32F407";
}

static Status_t SetState(LedId_t led, bool state)
{
    Status_t status = Validate(led);
    if (status != STATUS_SUCCESS)
        return status;
    uint32_t mask = UINT32_C(1) << led_pins[led];
    GPIOD->BSRR = state ? mask : (mask << 16U);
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
    *state = (GPIOD->ODR & (UINT32_C(1) << led_pins[led])) != 0U;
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
    if (!initialized || delay_ms == 0U)
        return;

    SysTick->CTRL = 0U;
    SysTick->LOAD = ticks_per_ms - 1U;
    SysTick->VAL = 0U;
    /* Core clock, counter enabled, interrupt disabled. */
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk;

    while (delay_ms != 0U) {
        while ((SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk) == 0U) {
            /* Poll until the counter reaches zero. */
        }
        --delay_ms;
    }
    SysTick->CTRL = 0U;
    SysTick->VAL = 0U;
}

void Platform_Log(const char *label, const char *value)
{
    /* No UART/stdio dependency on this target. */
    (void)label;
    (void)value;
}

void Platform_Finish(void)
{
    for (;;) {
        __WFI();
    }
}
#endif
