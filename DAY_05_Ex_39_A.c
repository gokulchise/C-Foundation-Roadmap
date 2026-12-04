#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <assert.h>

/*========================================================
 * 1. INDIVIDUAL STATUS FLAG DEFINITIONS
 *========================================================*/

#define STATUS_READY          (1U << 0)
#define STATUS_BUSY           (1U << 1)
#define STATUS_COMPLETE       (1U << 2)
#define STATUS_COMM_ERROR     (1U << 3)
#define STATUS_OVERCURRENT    (1U << 4)
#define STATUS_OVERTEMP       (1U << 5)
#define STATUS_UNDERVOLTAGE   (1U << 6)
#define STATUS_RESERVED       (1U << 7)

/*========================================================
 * 2. COMBINED STATUS MASKS
 *========================================================*/

#define STATUS_OPERATING_MASK       \
    (STATUS_READY | STATUS_BUSY)

#define STATUS_CRITICAL_FAULT_MASK  \
    (STATUS_OVERCURRENT |           \
     STATUS_OVERTEMP |              \
     STATUS_UNDERVOLTAGE)

#define STATUS_ALL_FAULT_MASK       \
    (STATUS_COMM_ERROR | STATUS_CRITICAL_FAULT_MASK)

#define STATUS_ACK_MASK             \
    (STATUS_COMPLETE | STATUS_ALL_FAULT_MASK)

#define STATUS_VALID_MASK           \
    (STATUS_OPERATING_MASK | STATUS_ACK_MASK)

/*========================================================
 * 3. ENUMERATION DEFINITIONS
 *========================================================*/

typedef enum {
    STATUS_OK = 0,
    STATUS_INVALID_PARAM,
    STATUS_INVALID_MASK
} eStatusResult;

typedef enum {
    FAULT_NONE = 0,
    FAULT_OVERCURRENT,
    FAULT_OVERTEMP,
    FAULT_UNDERVOLTAGE,
    FAULT_COMMUNICATION
} eFaultType;

/*========================================================
 * 4. FUNCTION DECLARATIONS
 *========================================================*/

eStatusResult Status_SetFlags(
    uint8_t *reg, uint8_t mask);

eStatusResult Status_ClearFlags(
    uint8_t *reg, uint8_t mask);

eStatusResult Status_CheckAny(
    const uint8_t *reg, uint8_t mask, bool *isActive);

eStatusResult Status_CheckAll(
    const uint8_t *reg, uint8_t mask, bool *isActive);

eStatusResult Status_GetHighestFault(
    const uint8_t *reg, eFaultType *fault);

eStatusResult Status_AcknowledgeFlags(
    uint8_t *reg, uint8_t mask);

const char *Status_GetFaultText(eFaultType fault);

static bool Status_IsValidMask(
    uint8_t mask, uint8_t allowedMask);

static void Status_PrintBinary(uint8_t reg);

static void Status_PrintRegister(
    const char *operation, uint8_t reg);

static bool Status_CheckResult(
    eStatusResult result, const char *operation);

static void Status_RunBoundaryTests(void);

/*========================================================
 * 5. APPLICATION
 *========================================================*/

int main(void)
{
    uint8_t statusReg = 0x00U;

    eStatusResult result;
    eFaultType fault = FAULT_NONE;
    bool isActive = false;

    printf("============================================\n");
    printf(" MOTOR DRIVER STATUS AND FAULT MANAGEMENT\n");
    printf("============================================\n");
    printf("%-30s %-8s %s\n",
           "Operation", "HEX", "BINARY");
    printf("--------------------------------------------\n");

    Status_PrintRegister("Initial Register", statusReg);

    /* Set READY */
    result = Status_SetFlags(&statusReg, STATUS_READY);

    if (!Status_CheckResult(result, "Set READY")) {
        return 1;
    }

    Status_PrintRegister("Set READY", statusReg);

    /* Set BUSY */
    result = Status_SetFlags(&statusReg, STATUS_BUSY);

    if (!Status_CheckResult(result, "Set BUSY")) {
        return 1;
    }

    Status_PrintRegister("Set BUSY", statusReg);

    /* Clear BUSY */
    result = Status_ClearFlags(&statusReg, STATUS_BUSY);

    if (!Status_CheckResult(result, "Clear BUSY")) {
        return 1;
    }

    Status_PrintRegister("Clear BUSY", statusReg);

    /* Set COMPLETE */
    result = Status_SetFlags(&statusReg, STATUS_COMPLETE);

    if (!Status_CheckResult(result, "Set COMPLETE")) {
        return 1;
    }

    Status_PrintRegister("Set COMPLETE", statusReg);

    /* Simulate overcurrent and overtemperature */
    result = Status_SetFlags(
        &statusReg,
        STATUS_OVERCURRENT | STATUS_OVERTEMP);

    if (!Status_CheckResult(result, "Set OC and OT")) {
        return 1;
    }

    Status_PrintRegister("Set OC and OT", statusReg);

    /* Check ANY critical fault */
    result = Status_CheckAny(
        &statusReg,
        STATUS_CRITICAL_FAULT_MASK,
        &isActive);

    if (!Status_CheckResult(result, "Check ANY")) {
        return 1;
    }

    printf("\nANY critical fault active : %s\n",
           isActive ? "TRUE" : "FALSE");

    /* Check ALL critical faults */
    result = Status_CheckAll(
        &statusReg,
        STATUS_CRITICAL_FAULT_MASK,
        &isActive);

    if (!Status_CheckResult(result, "Check ALL")) {
        return 1;
    }

    printf("ALL critical faults active: %s\n",
           isActive ? "TRUE" : "FALSE");

    /* Identify highest-priority fault */
    result = Status_GetHighestFault(&statusReg, &fault);

    if (!Status_CheckResult(result, "Get fault")) {
        return 1;
    }

    printf("Highest priority fault    : %s\n\n",
           Status_GetFaultText(fault));

    /* Acknowledge COMPLETE */
    result = Status_AcknowledgeFlags(
        &statusReg, STATUS_COMPLETE);

    if (!Status_CheckResult(result, "ACK COMPLETE")) {
        return 1;
    }

    Status_PrintRegister("Acknowledge COMPLETE", statusReg);

    /* Acknowledge OVERCURRENT */
    result = Status_AcknowledgeFlags(
        &statusReg, STATUS_OVERCURRENT);

    if (!Status_CheckResult(result, "ACK OVERCURRENT")) {
        return 1;
    }

    Status_PrintRegister("Acknowledge OVERCURRENT", statusReg);

    /* Identify remaining highest-priority fault */
    result = Status_GetHighestFault(&statusReg, &fault);

    if (!Status_CheckResult(result, "Get fault")) {
        return 1;
    }

    printf("\nHighest priority fault    : %s\n\n",
           Status_GetFaultText(fault));

    /* Simulate undervoltage and communication error */
    result = Status_SetFlags(
        &statusReg,
        STATUS_UNDERVOLTAGE | STATUS_COMM_ERROR);

    if (!Status_CheckResult(result, "Set UV and COMM_ERROR")) {
        return 1;
    }

    Status_PrintRegister("Set UV and COMM_ERROR", statusReg);

    /* Identify highest-priority fault */
    result = Status_GetHighestFault(&statusReg, &fault);

    if (!Status_CheckResult(result, "Get fault")) {
        return 1;
    }

    printf("\nHighest priority fault    : %s\n\n",
           Status_GetFaultText(fault));

    /* Acknowledge all fault flags */
    result = Status_AcknowledgeFlags(
        &statusReg, STATUS_ALL_FAULT_MASK);

    if (!Status_CheckResult(result, "ACK all faults")) {
        return 1;
    }

    Status_PrintRegister("Acknowledge all faults", statusReg);

    /* Verify that no fault flags remain */
    result = Status_CheckAny(
        &statusReg, STATUS_ALL_FAULT_MASK, &isActive);

    if (!Status_CheckResult(result, "Check remaining faults")) {
        return 1;
    }

    printf("\nANY fault active          : %s\n",
           isActive ? "TRUE" : "FALSE");

    result = Status_GetHighestFault(&statusReg, &fault);

    if (!Status_CheckResult(result, "Get final fault")) {
        return 1;
    }

    printf("Highest priority fault    : %s\n",
           Status_GetFaultText(fault));

    printf("\n--------------------------------------------\n");

    Status_PrintRegister("Final Register", statusReg);

    printf("============================================\n");

    /* Execute boundary-condition tests */
    Status_RunBoundaryTests();

    return 0;
}

/*========================================================
 * 6. COMMON MASK VALIDATION
 *========================================================*/

static bool Status_IsValidMask(
    uint8_t mask, uint8_t allowedMask)
{
    if (mask == 0U) {
        return false;
    }

    if ((mask & (uint8_t)~allowedMask) != 0U) {
        return false;
    }

    return true;
}

/*========================================================
 * 7. SET STATUS FLAGS
 *========================================================*/

eStatusResult Status_SetFlags(
    uint8_t *reg, uint8_t mask)
{
    if (reg == NULL) {
        return STATUS_INVALID_PARAM;
    }

    if (!Status_IsValidMask(mask, STATUS_VALID_MASK)) {
        return STATUS_INVALID_MASK;
    }

    *reg = (uint8_t)(*reg | mask);

    return STATUS_OK;
}

/*========================================================
 * 8. CLEAR STATUS FLAGS
 *========================================================*/

eStatusResult Status_ClearFlags(
    uint8_t *reg, uint8_t mask)
{
    if (reg == NULL) {
        return STATUS_INVALID_PARAM;
    }

    if (!Status_IsValidMask(mask, STATUS_VALID_MASK)) {
        return STATUS_INVALID_MASK;
    }

    *reg = (uint8_t)(*reg & (uint8_t)~mask);

    return STATUS_OK;
}

/*========================================================
 * 9. CHECK ANY FLAGS
 *========================================================*/

eStatusResult Status_CheckAny(
    const uint8_t *reg, uint8_t mask, bool *isActive)
{
    if (reg == NULL || isActive == NULL) {
        return STATUS_INVALID_PARAM;
    }

    if (!Status_IsValidMask(mask, STATUS_VALID_MASK)) {
        return STATUS_INVALID_MASK;
    }

    *isActive = ((*reg & mask) != 0U);

    return STATUS_OK;
}

/*========================================================
 * 10. CHECK ALL FLAGS
 *========================================================*/

eStatusResult Status_CheckAll(
    const uint8_t *reg, uint8_t mask, bool *isActive)
{
    if (reg == NULL || isActive == NULL) {
        return STATUS_INVALID_PARAM;
    }

    if (!Status_IsValidMask(mask, STATUS_VALID_MASK)) {
        return STATUS_INVALID_MASK;
    }

    *isActive = ((*reg & mask) == mask);

    return STATUS_OK;
}

/*========================================================
 * 11. GET HIGHEST-PRIORITY FAULT
 *========================================================*/

eStatusResult Status_GetHighestFault(
    const uint8_t *reg, eFaultType *fault)
{
    if (reg == NULL || fault == NULL) {
        return STATUS_INVALID_PARAM;
    }

    /* Capture a single register snapshot */
    const uint8_t status = *reg;

    if ((status & STATUS_OVERCURRENT) != 0U) {
        *fault = FAULT_OVERCURRENT;
    }
    else if ((status & STATUS_OVERTEMP) != 0U) {
        *fault = FAULT_OVERTEMP;
    }
    else if ((status & STATUS_UNDERVOLTAGE) != 0U) {
        *fault = FAULT_UNDERVOLTAGE;
    }
    else if ((status & STATUS_COMM_ERROR) != 0U) {
        *fault = FAULT_COMMUNICATION;
    }
    else {
        *fault = FAULT_NONE;
    }

    return STATUS_OK;
}

/*========================================================
 * 12. ACKNOWLEDGE FLAGS - W1C SIMULATION
 *========================================================*/

eStatusResult Status_AcknowledgeFlags(
    uint8_t *reg, uint8_t mask)
{
    if (reg == NULL) {
        return STATUS_INVALID_PARAM;
    }

    if (!Status_IsValidMask(mask, STATUS_ACK_MASK)) {
        return STATUS_INVALID_MASK;
    }

    /*
     * Simulate hardware W1C behavior using RAM.
     * Writing a logical 1 clears the selected flag.
     */

    *reg = (uint8_t)(*reg & (uint8_t)~mask);

    return STATUS_OK;
}

/*========================================================
 * 13. CONVERT FAULT ENUM TO TEXT
 *========================================================*/

const char *Status_GetFaultText(eFaultType fault)
{
    switch (fault) {
        case FAULT_NONE:
            return "NO FAULT";

        case FAULT_OVERCURRENT:
            return "OVERCURRENT";

        case FAULT_OVERTEMP:
            return "OVERTEMPERATURE";

        case FAULT_UNDERVOLTAGE:
            return "UNDERVOLTAGE";

        case FAULT_COMMUNICATION:
            return "COMMUNICATION ERROR";

        default:
            return "UNKNOWN FAULT";
    }
}

/*========================================================
 * 14. PORTABLE BINARY PRINTING
 *========================================================*/

static void Status_PrintBinary(uint8_t reg)
{
    for (int bit = 7; bit >= 0; bit--) {
        printf("%u", (unsigned)((reg >> bit) & 1U));
    }
}

/*========================================================
 * 15. PRINT REGISTER
 *========================================================*/

static void Status_PrintRegister(
    const char *operation, uint8_t reg)
{
    printf("%-30s 0x%02X     ",
           operation, (unsigned)reg);

    Status_PrintBinary(reg);

    printf("\n");
}

/*========================================================
 * 16. APPLICATION ERROR HANDLING
 *========================================================*/

static bool Status_CheckResult(
    eStatusResult result, const char *operation)
{
    if (result != STATUS_OK) {
        printf("ERROR: %s failed. Status = %u\n",
               operation, (unsigned)result);

        return false;
    }

    return true;
}

/*========================================================
 * 17. BOUNDARY-CONDITION TESTING
 *========================================================*/

static void Status_RunBoundaryTests(void)
{
#ifndef NDEBUG

    uint8_t reg = 0x35U;
    bool isActive = true;
    eFaultType fault = FAULT_NONE;

    printf("\n========== BOUNDARY TESTS ==========\n");

    /* Test 1: NULL register */
    assert(Status_SetFlags(NULL, STATUS_READY)
           == STATUS_INVALID_PARAM);

    /* Test 2: Zero mask */
    assert(Status_SetFlags(&reg, 0U)
           == STATUS_INVALID_MASK);
    assert(reg == 0x35U);

    /* Test 3: Reserved bit */
    assert(Status_SetFlags(&reg, STATUS_RESERVED)
           == STATUS_INVALID_MASK);
    assert(reg == 0x35U);

    /* Test 4: Clear reserved bit */
    assert(Status_ClearFlags(&reg, STATUS_RESERVED)
           == STATUS_INVALID_MASK);
    assert(reg == 0x35U);

    /* Test 5: NULL output pointer */
    assert(Status_CheckAny(&reg, STATUS_READY, NULL)
           == STATUS_INVALID_PARAM);

    /* Test 6: ALL with zero mask */
    assert(Status_CheckAll(&reg, 0U, &isActive)
           == STATUS_INVALID_MASK);
    assert(isActive == true);

    /* Test 7: Acknowledge READY */
    assert(Status_AcknowledgeFlags(&reg, STATUS_READY)
           == STATUS_INVALID_MASK);
    assert(reg == 0x35U);

    /* Test 8: Acknowledge BUSY */
    assert(Status_AcknowledgeFlags(&reg, STATUS_BUSY)
           == STATUS_INVALID_MASK);
    assert(reg == 0x35U);

    /* Test 9: Mixed valid and invalid ACK mask */
    assert(Status_AcknowledgeFlags(
               &reg, STATUS_READY | STATUS_COMPLETE)
           == STATUS_INVALID_MASK);
    assert(reg == 0x35U);

    /* Test 10: Acknowledge inactive flag */
    assert(Status_AcknowledgeFlags(&reg, STATUS_COMM_ERROR)
           == STATUS_OK);
    assert(reg == 0x35U);

    /* Test 11: Acknowledge all faults */
    assert(Status_AcknowledgeFlags(&reg, STATUS_ALL_FAULT_MASK)
           == STATUS_OK);
    assert(reg == 0x05U);

    /* Test 12: NULL fault output */
    reg = 0x35U;

    assert(Status_GetHighestFault(&reg, NULL)
           == STATUS_INVALID_PARAM);
    assert(reg == 0x35U);

    /* Test 13: No fault */
    reg = 0x00U;

    assert(Status_GetHighestFault(&reg, &fault)
           == STATUS_OK);
    assert(fault == FAULT_NONE);
    assert(reg == 0x00U);

    /* Test 14: Multiple active faults */
    reg = 0x78U;

    assert(Status_GetHighestFault(&reg, &fault)
           == STATUS_OK);
    assert(fault == FAULT_OVERCURRENT);
    assert(reg == 0x78U);

    /* Test 15: Preserve existing reserved bit */
    reg = 0x80U;

    assert(Status_SetFlags(&reg, STATUS_READY)
           == STATUS_OK);
    assert(reg == 0x81U);

    /* Test 16: Preserve output on invalid ANY mask */
    isActive = false;

    assert(Status_CheckAny(&reg, STATUS_RESERVED, &isActive)
           == STATUS_INVALID_MASK);
    assert(isActive == false);

    /* Test 17: Preserve fault output on failure */
    fault = FAULT_OVERTEMP;

    assert(Status_GetHighestFault(NULL, &fault)
           == STATUS_INVALID_PARAM);
    assert(fault == FAULT_OVERTEMP);

    printf("All 17 boundary tests PASSED.\n");
    printf("====================================\n");

#else

    printf("\nBoundary tests disabled by NDEBUG.\n");

#endif
}

