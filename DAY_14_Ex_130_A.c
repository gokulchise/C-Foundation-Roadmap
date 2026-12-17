#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <assert.h>

/* Register bit masks */
#define ENABLE_MASK    (UINT32_C(1) << 0U)
#define MODE_MASK      (UINT32_C(1) << 1U)
#define INTERRUPT_MASK (UINT32_C(1) << 2U)
#define ERROR_MASK     (UINT32_C(1) << 7U)

#define SPEED_POS      8U
#define SPEED_MASK     (UINT32_C(0x0F) << SPEED_POS)

/* Simulated hardware registers */
volatile uint32_t CONTROL_REG = 0U;
volatile uint32_t STATUS_REG  = 0xA5U;

/* Register operation status codes */
typedef enum
{
    REG_SUCCESS,
    REG_NULL_POINTER,
    REG_INVALID_POSITION,
    REG_INVALID_VALUE

} RegStatus_t;

/* Set register bits */
static inline RegStatus_t REG_SetBits(
    volatile uint32_t *reg, uint32_t mask)
{
    if (reg == NULL)
        return REG_NULL_POINTER;

    *reg |= mask;

    return REG_SUCCESS;
}

/* Clear register bits */
static inline RegStatus_t REG_ClearBits(
    volatile uint32_t *reg, uint32_t mask)
{
    if (reg == NULL)
        return REG_NULL_POINTER;

    *reg &= (uint32_t)~mask;

    return REG_SUCCESS;
}

/* Toggle register bits */
static inline RegStatus_t REG_ToggleBits(
    volatile uint32_t *reg, uint32_t mask)
{
    if (reg == NULL)
        return REG_NULL_POINTER;

    *reg ^= mask;

    return REG_SUCCESS;
}

/* Read selected register bits */
static inline RegStatus_t REG_ReadBits(
    const volatile uint32_t *reg,
    uint32_t mask, uint32_t *result)
{
    if (reg == NULL || result == NULL)
        return REG_NULL_POINTER;

    *result = *reg & mask;

    return REG_SUCCESS;
}

/* Write a multi-bit register field */
static inline RegStatus_t REG_WriteField(
    volatile uint32_t *reg,
    uint32_t mask,
    uint8_t position,
    uint32_t value)
{
    if (reg == NULL)
        return REG_NULL_POINTER;

    /* Validate shift position */
    if (position >= 32U)
        return REG_INVALID_POSITION;

    /* Normalize field mask */
    uint32_t field = mask >> position;

    /* Validate mask and alignment */
    if (field == 0U ||
        (field << position) != mask ||
        (field & (field + UINT32_C(1))) != 0U)
    {
        return REG_INVALID_VALUE;
    }

    /* Validate field value */
    if (value > field)
        return REG_INVALID_VALUE;

    /* Clear old field and insert new value */
    *reg = (*reg & (uint32_t)~mask) |
           ((value << position) & mask);

    return REG_SUCCESS;
}

/* Display control register */
static void Print_Control(const char *label)
{
    printf("%-20s: 0x%08" PRIX32 "\n",
           label, CONTROL_REG);
}

/* Main function */
int main(void)
{
    uint32_t result = 0U;

    puts("--- Static Inline Register Operations ---\n");

    Print_Control("Initial CONTROL_REG");

    /* 1. Set register bits */
    assert(REG_SetBits(&CONTROL_REG, ENABLE_MASK)
           == REG_SUCCESS);

    assert(CONTROL_REG == 0x01U);

    Print_Control("Set ENABLE");

    assert(REG_SetBits(&CONTROL_REG, MODE_MASK)
           == REG_SUCCESS);

    assert(CONTROL_REG == 0x03U);

    Print_Control("Set MODE");

    assert(REG_SetBits(&CONTROL_REG, INTERRUPT_MASK)
           == REG_SUCCESS);

    assert(CONTROL_REG == 0x07U);

    Print_Control("Set INTERRUPT");

    /* 2. Clear register bits */
    assert(REG_ClearBits(&CONTROL_REG, MODE_MASK)
           == REG_SUCCESS);

    assert(CONTROL_REG == 0x05U);

    Print_Control("Clear MODE");

    /* 3. Toggle register bits */
    assert(REG_ToggleBits(&CONTROL_REG, ENABLE_MASK)
           == REG_SUCCESS);

    assert(CONTROL_REG == 0x04U);

    Print_Control("Toggle ENABLE");

    /* 4. Write speed field */
    assert(REG_WriteField(&CONTROL_REG, SPEED_MASK,
                          SPEED_POS, 10U) == REG_SUCCESS);

    assert(CONTROL_REG == 0xA04U);

    Print_Control("Write SPEED = 10");

    /* 5. Register read operations */
    puts("\n--- Register Read Operations ---\n");

    printf("STATUS_REG          : 0x%08" PRIX32 "\n",
           STATUS_REG);

    assert(REG_ReadBits(&STATUS_REG, ERROR_MASK, &result)
           == REG_SUCCESS);

    assert(result == 0x80U);

    printf("Error Bit           : %s\n",
           result ? "SET" : "CLEAR");

    assert(REG_ReadBits(&STATUS_REG, INTERRUPT_MASK,
                        &result) == REG_SUCCESS);

    assert(result == 0x04U);

    printf("Interrupt Bit       : %s\n",
           result ? "SET" : "CLEAR");

    assert(REG_ReadBits(&CONTROL_REG, SPEED_MASK,
                        &result) == REG_SUCCESS);

    printf("Speed Field         : %" PRIu32 "\n",
           result >> SPEED_POS);

    /* 6. Verification */
    puts("\n--- Verification ---\n");

    puts("Set Bits Test            : PASSED");
    puts("Clear Bits Test          : PASSED");
    puts("Toggle Bits Test         : PASSED");

    assert(result == 0xA00U && STATUS_REG == 0xA5U);

    puts("Read Bits Test           : PASSED");

    /* Field boundary tests */
    assert(REG_WriteField(&CONTROL_REG, SPEED_MASK,
                          SPEED_POS, 15U) == REG_SUCCESS);

    assert(CONTROL_REG == 0xF04U);

    assert(REG_WriteField(&CONTROL_REG, SPEED_MASK,
                          SPEED_POS, 0U) == REG_SUCCESS);

    assert(CONTROL_REG == 0x04U);

    puts("Write Field Test         : PASSED");

    /* NULL pointer tests */
    result = 123U;

    assert(REG_SetBits(NULL, ENABLE_MASK)
           == REG_NULL_POINTER);

    assert(REG_ClearBits(NULL, ENABLE_MASK)
           == REG_NULL_POINTER);

    assert(REG_ToggleBits(NULL, ENABLE_MASK)
           == REG_NULL_POINTER);

    assert(REG_ReadBits(NULL, ENABLE_MASK, &result)
           == REG_NULL_POINTER);

    assert(REG_ReadBits(&CONTROL_REG, ENABLE_MASK, NULL)
           == REG_NULL_POINTER);

    assert(REG_WriteField(NULL, SPEED_MASK, SPEED_POS, 1U)
           == REG_NULL_POINTER);

    assert(result == 123U);

    puts("NULL Pointer Test        : PASSED");

    /* Invalid shift position */
    assert(REG_WriteField(&CONTROL_REG, SPEED_MASK, 32U, 1U)
           == REG_INVALID_POSITION);

    puts("Invalid Position Test    : PASSED");

    /* Invalid field value */
    assert(REG_WriteField(&CONTROL_REG, SPEED_MASK,
                          SPEED_POS, 16U) == REG_INVALID_VALUE);

    puts("Invalid Field Value Test : PASSED");

    /* Invalid mask tests */
    assert(REG_WriteField(&CONTROL_REG, 0U, 0U, 0U)
           == REG_INVALID_VALUE);

    assert(REG_WriteField(&CONTROL_REG, 0x500U, 8U, 1U)
           == REG_INVALID_VALUE);

    assert(REG_WriteField(&CONTROL_REG, SPEED_MASK, 9U, 1U)
           == REG_INVALID_VALUE);

    assert(REG_WriteField(&CONTROL_REG, SPEED_MASK, 7U, 1U)
           == REG_INVALID_VALUE);

    assert(CONTROL_REG == 0x04U);

    puts("Invalid Mask Test        : PASSED");

    /* Verify unrelated bit preservation */
    CONTROL_REG = 0xA5A5F0F0U;

    assert(REG_WriteField(&CONTROL_REG, SPEED_MASK,
                          SPEED_POS, 10U) == REG_SUCCESS);

    assert(CONTROL_REG == 0xA5A5FAF0U);

    /* Full-width field test */
    assert(REG_WriteField(&CONTROL_REG, UINT32_MAX,
                          0U, UINT32_MAX) == REG_SUCCESS);

    assert(CONTROL_REG == UINT32_MAX);

    /* Highest bit boundary test */
    assert(REG_WriteField(&CONTROL_REG,
                          UINT32_C(1) << 31U,
                          31U, 0U) == REG_SUCCESS);

    assert(CONTROL_REG == 0x7FFFFFFFU);

    puts("Bit Preservation Test   : PASSED");

    /* Single argument evaluation test */
    volatile uint32_t regs[2] = {0U, 0U};

    size_t index = 0U;
    uint32_t mask = 1U;

    assert(REG_SetBits(&regs[index++], mask++)
           == REG_SUCCESS);

    assert(index == 1U &&
           mask == 2U &&
           regs[0] == 1U &&
           regs[1] == 0U);

    puts("Single Evaluation Test   : PASSED");

    puts("\nRegister Operation Status: COMPLETED");

    return 0;
}