
#include <stdio.h>
#include <stdint.h>

/* Register field positions */
#define ENABLE_POS       (0U)
#define MODE_POS         (1U)
#define SPEED_POS        (3U)
#define INTERRUPT_POS    (5U)

/* Register field masks */
#define ENABLE_MASK      (0x01U)
#define MODE_MASK        (0x06U)
#define SPEED_MASK       (0x18U)
#define INTERRUPT_MASK   (0x20U)
#define RESERVED_MASK    (0xC0U)

/* Update enable field */
uint8_t SetEnable(uint8_t reg, uint8_t enable)
{
    if (enable > 1U)
    {
        return reg;
    }

    reg &= (uint8_t)~ENABLE_MASK;
    reg |= (uint8_t)(enable << ENABLE_POS);

    return reg;
}

/* Update mode field */
uint8_t SetMode(uint8_t reg, uint8_t mode)
{
    if (mode > 3U)
    {
        return reg;
    }

    reg &= (uint8_t)~MODE_MASK;
    reg |= (uint8_t)(mode << MODE_POS);

    return reg;
}

/* Update speed field */
uint8_t SetSpeed(uint8_t reg, uint8_t speed)
{
    if (speed > 3U)
    {
        return reg;
    }

    reg &= (uint8_t)~SPEED_MASK;
    reg |= (uint8_t)(speed << SPEED_POS);

    return reg;
}

/* Update interrupt field */
uint8_t SetInterrupt(uint8_t reg, uint8_t interrupt)
{
    if (interrupt > 1U)
    {
        return reg;
    }

    reg &= (uint8_t)~INTERRUPT_MASK;
    reg |= (uint8_t)(interrupt << INTERRUPT_POS);

    return reg;
}

/* Safely update all control register fields */
uint8_t UpdateControlRegister(uint8_t reg,
                              uint8_t enable,
                              uint8_t mode,
                              uint8_t speed,
                              uint8_t interrupt)
{
    /* Validate all inputs before modifying the register */
    if ((enable > 1U)    ||
        (mode > 3U)      ||
        (speed > 3U)     ||
        (interrupt > 1U))
    {
        return reg;
    }

    reg = SetEnable(reg, enable);
    reg = SetMode(reg, mode);
    reg = SetSpeed(reg, speed);
    reg = SetInterrupt(reg, interrupt);

    return reg;
}

/* Main function */
int main(void)
{
    uint8_t control_reg = 0xA5U;

    uint8_t enable    = 1U;
    uint8_t mode      = 2U;
    uint8_t speed     = 3U;
    uint8_t interrupt = 1U;

    uint8_t updated_reg;
    uint8_t changed_bits;

    updated_reg = UpdateControlRegister(control_reg,
                                        enable,
                                        mode,
                                        speed,
                                        interrupt);

    changed_bits = control_reg ^ updated_reg;

    printf("Original Register       : 0x%02X\n",
           (unsigned int)control_reg);

    printf("\nEnable                  : %u\n",
           (unsigned int)enable);

    printf("Mode                    : %u\n",
           (unsigned int)mode);

    printf("Speed                   : %u\n",
           (unsigned int)speed);

    printf("Interrupt               : %u\n",
           (unsigned int)interrupt);

    printf("\nUpdated Register        : 0x%02X\n",
           (unsigned int)updated_reg);

    printf("Changed Bits            : 0x%02X\n",
           (unsigned int)changed_bits);

    printf("\nReserved Bits Preserved : %s\n",
           ((control_reg & RESERVED_MASK) ==
            (updated_reg & RESERVED_MASK)) ? "YES" : "NO");

    return 0;
}


