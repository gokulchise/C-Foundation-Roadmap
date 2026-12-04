#include <stdio.h>
#include <stdint.h>

#define GPIO_REGISTER_WIDTH  8U
#define GPIO_INVALID_BIT     0xFFU

// -----------------------------------------
// Function declarations
// -----------------------------------------

uint8_t GPIO_SetBit(uint8_t reg, uint8_t bitPosition);
uint8_t GPIO_ClearBit(uint8_t reg, uint8_t bitPosition);
uint8_t GPIO_ToggleBit(uint8_t reg, uint8_t bitPosition);
uint8_t GPIO_ReadBit(uint8_t reg, uint8_t bitPosition);

void GPIO_PrintBinary(uint8_t reg);
void GPIO_PrintRegister(const char *operation, uint8_t reg);

void GPIO_RunInvalidTests(void);

// -----------------------------------------
// Main application
// -----------------------------------------

int main(void)
{
    uint8_t gpioRegister = 0x00U;
    uint8_t bitStatus;

    printf("===============================================\n");
    printf("       GPIO REGISTER BIT MANIPULATION\n");
    printf("===============================================\n\n");

    printf("%-25s %-8s %s\n",
           "Operation", "HEX", "BINARY");

    printf("-----------------------------------------------\n");

    // Step 1: Initial register
    GPIO_PrintRegister("01. Initial Register", gpioRegister);

    // Step 2: Set bit 2
    gpioRegister = GPIO_SetBit(gpioRegister, 2U);
    GPIO_PrintRegister("02. SET Bit 2", gpioRegister);

    // Step 3: Set bit 5
    gpioRegister = GPIO_SetBit(gpioRegister, 5U);
    GPIO_PrintRegister("03. SET Bit 5", gpioRegister);

    // Step 4: Clear bit 2
    gpioRegister = GPIO_ClearBit(gpioRegister, 2U);
    GPIO_PrintRegister("04. CLEAR Bit 2", gpioRegister);

    // Step 5: Toggle bit 5
    gpioRegister = GPIO_ToggleBit(gpioRegister, 5U);
    GPIO_PrintRegister("05. TOGGLE Bit 5", gpioRegister);

    // Step 6: Set bit 7
    gpioRegister = GPIO_SetBit(gpioRegister, 7U);
    GPIO_PrintRegister("06. SET Bit 7", gpioRegister);

    // -----------------------------------------
    // Read bit 7
    // -----------------------------------------

    bitStatus = GPIO_ReadBit(gpioRegister, 7U);

    printf("\n===============================================\n");
    printf("               GPIO BIT STATUS\n");
    printf("===============================================\n\n");

    printf("Register Value  : 0x%02X\n",
           (unsigned)gpioRegister);

    printf("Register Binary : ");
    GPIO_PrintBinary(gpioRegister);
    printf("\n");

    printf("Bit Position    : 7\n");

    if (bitStatus == GPIO_INVALID_BIT) {
        printf("Bit Status      : INVALID POSITION\n");
    }
    else {
        printf("Bit Status      : %s (%u)\n",
               bitStatus == 1U ? "HIGH" : "LOW",
               (unsigned)bitStatus);
    }

    // -----------------------------------------
    // Invalid input tests
    // -----------------------------------------

    GPIO_RunInvalidTests();

    printf("\n===============================================\n");
    printf("           EXERCISE 37 COMPLETED\n");
    printf("===============================================\n");

    return 0;
}

// -----------------------------------------
// GPIO SET BIT
// -----------------------------------------

uint8_t GPIO_SetBit(uint8_t reg, uint8_t bitPosition)
{
    if (bitPosition >= GPIO_REGISTER_WIDTH) {
        return reg;
    }

    return (uint8_t)(reg | (1U << bitPosition));
}

// -----------------------------------------
// GPIO CLEAR BIT
// -----------------------------------------

uint8_t GPIO_ClearBit(uint8_t reg, uint8_t bitPosition)
{
    if (bitPosition >= GPIO_REGISTER_WIDTH) {
        return reg;
    }

    return (uint8_t)(reg & ~(1U << bitPosition));
}

// -----------------------------------------
// GPIO TOGGLE BIT
// -----------------------------------------

uint8_t GPIO_ToggleBit(uint8_t reg, uint8_t bitPosition)
{
    if (bitPosition >= GPIO_REGISTER_WIDTH) {
        return reg;
    }

    return (uint8_t)(reg ^ (1U << bitPosition));
}

// -----------------------------------------
// GPIO READ BIT
// -----------------------------------------

uint8_t GPIO_ReadBit(uint8_t reg, uint8_t bitPosition)
{
    if (bitPosition >= GPIO_REGISTER_WIDTH) {
        return GPIO_INVALID_BIT;
    }

    return (uint8_t)((reg >> bitPosition) & 1U);
}

// -----------------------------------------
// PRINT REGISTER IN BINARY
// -----------------------------------------

void GPIO_PrintBinary(uint8_t reg)
{
    for (int bit = 7; bit >= 0; bit--) {

        printf("%u",
               (unsigned)((reg >> bit) & 1U));

        if (bit == 4) {
            printf(" ");
        }
    }
}

// -----------------------------------------
// PRINT REGISTER IN HEX + BINARY
// -----------------------------------------

void GPIO_PrintRegister(const char *operation, uint8_t reg)
{
    printf("%-25s 0x%02X     ",
           operation,
           (unsigned)reg);

    GPIO_PrintBinary(reg);

    printf("\n");
}

// -----------------------------------------
// INVALID INPUT VALIDATION TESTS
// -----------------------------------------

void GPIO_RunInvalidTests(void)
{
    uint8_t testReg = 0xA5U;
    uint8_t result;

    printf("\n===============================================\n");
    printf("             INVALID INPUT TESTS\n");
    printf("===============================================\n\n");

    printf("%-20s %-12s %s\n",
           "Test", "Result", "Status");

    printf("-----------------------------------------------\n");

    // Test 1: Invalid SET
    result = GPIO_SetBit(testReg, 8U);

    printf("%-20s 0x%02X         %s\n",
           "SET Bit 8",
           (unsigned)result,
           result == testReg ? "PASS" : "FAIL");

    // Test 2: Invalid CLEAR
    result = GPIO_ClearBit(testReg, 9U);

    printf("%-20s 0x%02X         %s\n",
           "CLEAR Bit 9",
           (unsigned)result,
           result == testReg ? "PASS" : "FAIL");

    // Test 3: Invalid TOGGLE
    result = GPIO_ToggleBit(testReg, 10U);

    printf("%-20s 0x%02X         %s\n",
           "TOGGLE Bit 10",
           (unsigned)result,
           result == testReg ? "PASS" : "FAIL");

    // Test 4: Invalid READ
    result = GPIO_ReadBit(testReg, 8U);

    printf("%-20s 0x%02X         %s\n",
           "READ Bit 8",
           (unsigned)result,
           result == GPIO_INVALID_BIT ? "PASS" : "FAIL");
}