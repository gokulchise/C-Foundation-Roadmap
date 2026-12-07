Exercise 87 — Modular GPIO Driver Interface

Concepts: Structures, function pointers, bit manipulation, hardware abstraction and driver architecture.

1. Objective
Write a modular GPIO driver to set and clear individual bits in a simulated 8-bit GPIO register using a register context and a write callback function.

2. Input
uint8_t gpio_register = 0x00U;

uint8_t pin = 3U;

Operation	            Expected register
Initialize register	    0x00
Set bit 3	            0x08
Set invalid bit 8	    0x08 — Unchanged
Clear bit 3	            0x00

3. Driver architecture

                    Application Layer [ main() ] 
                                |
                                |
                    GPIO Driver Interface [ GPIO_WritePin() ]
                                |
                                |
                    Hardware Abstraction [ Context + Write callback ] 
                                |
                                |
                        Simulated GPIO Register 
        B7      B6      B5      B4      B3      B2      B1      B0 
        0       0       0       0       1       0       0       0 

                        Register = 0x08 

The application accesses the GPIO register through a driver interface rather than modifying the register directly.

4. Programming requirements
- Define a GPIO driver structure:
typedef struct
{
    void *context;

    void (*write)(void *context,
                  uint8_t pin,
                  uint8_t value);

} GPIO_Driver_t;

- Implement the following functions:
void GPIO_MockWrite(void *context,
                    uint8_t pin,
                    uint8_t value);

uint8_t GPIO_WritePin(const GPIO_Driver_t *driver,
                      uint8_t pin,
                      uint8_t value);

Conditions:
- Support GPIO pins 0–7.
- Accept only values 0 and 1.
- Preserve unrelated register bits.
- Validate driver, context and function pointers.
- Return 1U for success and 0U for invalid parameters.
- Use assert() to verify test results.
- Do not use dynamic memory allocation.

5. Expected output

GPIO=0x08
Tests passed.

6. Hints
- Access the register through the context pointer:
uint8_t *reg = (uint8_t *)context;

- Set a bit:
*reg |= (uint8_t)(1U << pin);

- Clear a bit:
*reg &= (uint8_t)~(1U << pin);

- Invoke the write callback after validation:
driver->write(driver->context, pin, value);

7. Test cases
Test	                    Expected result
Set bit 3 of 0x00	        0x08
Set invalid bit 8	        Failure
Clear bit 3 of 0x08	        0x00
Set bit 3 of 0x80	        0x88
NULL driver	                Failure
NULL context	            Failure
NULL callback	            Failure
Pin value = 2	            Failure

Time complexity: O(1).
Auxiliary space: O(1).

Practical embedded applications: 
    Hardware abstraction layers (HAL), reusable peripheral drivers, portable firmware and hardware-independent unit testing.

Remember: 
    A modular driver separates application logic from hardware-specific implementation.

This exercise uses a simulated GPIO register rather than actual MCU hardware, with assertions enabled for testing.

Your task: 
    Write the complete C program implementing the modular GPIO driver and its unit tests.

