
#include <stdio.h>
#include <stdint.h>

/* Register bit definitions */
#define MOTOR_ENABLE    (1UL << 0U)
#define MOTOR_DIR       (1UL << 1U)
#define MOTOR_BRAKE     (1UL << 2U)
#define MOTOR_FAULT     (1UL << 3U)

/* Simulated hardware control register */
volatile uint32_t CONTROL_REG = 0x00000000U;

/* Write a complete register value */
void WriteRegister(volatile uint32_t *reg,
                   uint32_t value)
{
    if (reg != NULL)
    {
        *reg = value;
    }
}

/* Read the current register value */
uint32_t ReadRegister(const volatile uint32_t *reg)
{
    if (reg == NULL)
    {
        return 0U;
    }

    return *reg;
}

/* Set selected register bits */
void SetBits(volatile uint32_t *reg,
             uint32_t mask)
{
    if (reg != NULL)
    {
        *reg |= mask;
    }
}

/* Clear selected register bits */
void ClearBits(volatile uint32_t *reg,
               uint32_t mask)
{
    if (reg != NULL)
    {
        *reg &= ~mask;
    }
}

/* Toggle selected register bits */
void ToggleBits(volatile uint32_t *reg,
                uint32_t mask)
{
    if (reg != NULL)
    {
        *reg ^= mask;
    }
}

/* Check whether all selected bits are set */
uint8_t IsBitSet(const volatile uint32_t *reg,
                 uint32_t mask)
{
    if ((reg == NULL) || (mask == 0U))
    {
        return 0U;
    }

    return ((*reg & mask) == mask) ? 1U : 0U;
}

/* Main function */
int main(void)
{
    printf("Initial Register    : 0x%08lX\n",
           (unsigned long)ReadRegister(&CONTROL_REG));

    /* Enable motor */
    SetBits(&CONTROL_REG, MOTOR_ENABLE);

    printf("Motor Enabled       : 0x%08lX\n",
           (unsigned long)ReadRegister(&CONTROL_REG));

    /* Set motor direction */
    SetBits(&CONTROL_REG, MOTOR_DIR);

    printf("Direction Set       : 0x%08lX\n",
           (unsigned long)ReadRegister(&CONTROL_REG));

    /* Enable motor brake */
    SetBits(&CONTROL_REG, MOTOR_BRAKE);

    printf("Brake Enabled       : 0x%08lX\n",
           (unsigned long)ReadRegister(&CONTROL_REG));

    /* Disable motor brake */
    ClearBits(&CONTROL_REG, MOTOR_BRAKE);

    printf("Brake Disabled      : 0x%08lX\n",
           (unsigned long)ReadRegister(&CONTROL_REG));

    /* Toggle motor direction */
    ToggleBits(&CONTROL_REG, MOTOR_DIR);

    printf("Direction Toggled   : 0x%08lX\n",
           (unsigned long)ReadRegister(&CONTROL_REG));

    /* Simulate motor fault */
    SetBits(&CONTROL_REG, MOTOR_FAULT);

    printf("Fault Simulated     : 0x%08lX\n",
           (unsigned long)ReadRegister(&CONTROL_REG));

    /* Check motor status */
    printf("\nMotor Enable Status : %s\n",
           IsBitSet(&CONTROL_REG, MOTOR_ENABLE)
           ? "ON" : "OFF");

    printf("Motor Fault Status  : %s\n",
           IsBitSet(&CONTROL_REG, MOTOR_FAULT)
           ? "ACTIVE" : "INACTIVE");

    /* Reset the entire simulated register */
    WriteRegister(&CONTROL_REG, 0x00000000U);

    printf("\nRegister Reset      : 0x%08lX\n",
           (unsigned long)ReadRegister(&CONTROL_REG));

    return 0;
}