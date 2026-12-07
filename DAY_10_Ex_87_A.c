#include <stdio.h>
#include <stdint.h>
#include <assert.h>

#define GPIO_PIN_COUNT    (8U)

#define GPIO_LOW          (0U)
#define GPIO_HIGH         (1U)

#define GPIO_SUCCESS      (1U)
#define GPIO_FAILURE      (0U)

/* GPIO driver interface */
typedef struct
{
    void *context;

    void (*write)(void *context,
                  uint8_t pin,
                  uint8_t value);

} GPIO_Driver_t;

/* Simulated GPIO hardware implementation */
void GPIO_MockWrite(void *context,
                    uint8_t pin,
                    uint8_t value)
{
    uint8_t *reg = (uint8_t *)context;

    if (value == GPIO_HIGH)
    {
        /* Set the specified bit */
        *reg |= (uint8_t)(1U << pin);
    }
    else
    {
        /* Clear the specified bit */
        *reg &= (uint8_t)~(1U << pin);
    }
}

/* GPIO driver API */
uint8_t GPIO_WritePin(const GPIO_Driver_t *driver,
                      uint8_t pin,
                      uint8_t value)
{
    /* Validate driver parameters */
    if ((driver == NULL) ||
        (driver->context == NULL) ||
        (driver->write == NULL) ||
        (pin >= GPIO_PIN_COUNT) ||
        (value > GPIO_HIGH))
    {
        return GPIO_FAILURE;
    }

    /* Execute hardware-specific callback */
    driver->write(driver->context, pin, value);

    return GPIO_SUCCESS;
}

/* Main function */
int main(void)
{
    uint8_t gpio_register = 0x00U;
    uint8_t status;

    /* Initialize GPIO driver */
    GPIO_Driver_t gpio_driver = {
        .context = &gpio_register,
        .write = GPIO_MockWrite
    };

    /* Test 1: Set bit 3 */
    status = GPIO_WritePin(&gpio_driver, 3U, GPIO_HIGH);
    assert(status == GPIO_SUCCESS);
    assert(gpio_register == 0x08U);

    printf("GPIO=0x%02X\n", (unsigned int)gpio_register);

    /* Test 2: Invalid pin */
    status = GPIO_WritePin(&gpio_driver, 8U, GPIO_HIGH);
    assert(status == GPIO_FAILURE);
    assert(gpio_register == 0x08U);

    /* Test 3: Clear bit 3 */
    status = GPIO_WritePin(&gpio_driver, 3U, GPIO_LOW);
    assert(status == GPIO_SUCCESS);
    assert(gpio_register == 0x00U);

    /* Test 4: Preserve unrelated bits */
    gpio_register = 0x80U;

    status = GPIO_WritePin(&gpio_driver, 3U, GPIO_HIGH);
    assert(status == GPIO_SUCCESS);
    assert(gpio_register == 0x88U);

    /* Test 5: NULL driver */
    status = GPIO_WritePin(NULL, 3U, GPIO_HIGH);
    assert(status == GPIO_FAILURE);

    /* Test 6: NULL context */
    gpio_driver.context = NULL;

    status = GPIO_WritePin(&gpio_driver, 3U, GPIO_HIGH);
    assert(status == GPIO_FAILURE);

    gpio_driver.context = &gpio_register;

    /* Test 7: NULL callback */
    gpio_driver.write = NULL;

    status = GPIO_WritePin(&gpio_driver, 3U, GPIO_HIGH);
    assert(status == GPIO_FAILURE);

    gpio_driver.write = GPIO_MockWrite;

    /* Test 8: Invalid pin value */
    status = GPIO_WritePin(&gpio_driver, 3U, 2U);
    assert(status == GPIO_FAILURE);
    assert(gpio_register == 0x88U);

    printf("Tests passed.\n");

    return 0;
}