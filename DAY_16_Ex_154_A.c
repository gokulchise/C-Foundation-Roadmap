/*

Exercise 154: 
	Portable Bitmask-Based Register Structures
Difficulty: 
	Advanced
Concepts: 
	Register abstraction, bitmasks, bit shifting, read-modify-write, reserved bit preservation and portable register manipulation.


1. Objective
	Develop a portable register management system using fixed-width integers, bitmasks and shifts instead of compiler-dependent C bitfields.

*/


#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <inttypes.h>
#include <stdlib.h>

#define REG_ENABLE_MASK      (UINT32_C(1) << 0U)
#define REG_MODE_POS         1U
#define REG_MODE_MASK        (UINT32_C(3) << REG_MODE_POS)
#define REG_COMM_MASK        (UINT32_C(1) << 3U)
#define REG_OVERTEMP_MASK    (UINT32_C(1) << 4U)
#define REG_OVERCURRENT_MASK (UINT32_C(1) << 5U)
#define REG_UNDERVOLT_MASK   (UINT32_C(1) << 6U)
#define REG_FAULT_MASK       (UINT32_C(1) << 7U)
#define REG_PROTECTION_MASK  (REG_OVERTEMP_MASK | \
                             REG_OVERCURRENT_MASK | REG_UNDERVOLT_MASK)
#define REG_VALID_MASK       UINT32_C(0x000000FF)
#define REG_RESERVED_MASK    UINT32_C(0xFFFFFF00)

typedef struct { uint32_t control; } DeviceRegister_t;

typedef enum
{
    MODE_IDLE, MODE_RUNNING, MODE_STANDBY, MODE_FAULT
} DeviceMode_t;

typedef enum
{
    STATUS_SUCCESS,
    STATUS_NULL_POINTER,
    STATUS_INVALID_MODE,
    STATUS_INVALID_VALUE,
    STATUS_INVALID_MASK
} Status_t;

/* Replace only the selected bits. */
static uint32_t ReplaceField(uint32_t reg, uint32_t mask,
                             uint32_t bits)
{
    return (reg & ~mask) | (bits & mask);
}

Status_t Register_Init(DeviceRegister_t *device)
{
    if (device == NULL) return STATUS_NULL_POINTER;
    device->control = 0U;
    return STATUS_SUCCESS;
}

Status_t Register_SetEnabled(DeviceRegister_t *device,
                             uint8_t enabled)
{
    if (device == NULL) return STATUS_NULL_POINTER;
    if (enabled > 1U) return STATUS_INVALID_VALUE;
    device->control = ReplaceField(device->control, REG_ENABLE_MASK,
                                    enabled ? REG_ENABLE_MASK : 0U);
    return STATUS_SUCCESS;
}

Status_t Register_SetMode(DeviceRegister_t *device,
                          DeviceMode_t mode)
{
    if (device == NULL) return STATUS_NULL_POINTER;
    if (mode != MODE_IDLE && mode != MODE_RUNNING &&
        mode != MODE_STANDBY && mode != MODE_FAULT)
        return STATUS_INVALID_MODE;

    if ((device->control & REG_PROTECTION_MASK) != 0U &&
        mode != MODE_FAULT)
        return STATUS_INVALID_MODE;

    device->control = ReplaceField(device->control, REG_MODE_MASK,
                                  (uint32_t)mode << REG_MODE_POS);
    return STATUS_SUCCESS;
}

Status_t Register_GetMode(const DeviceRegister_t *device,
                          DeviceMode_t *mode)
{
    if (device == NULL || mode == NULL) return STATUS_NULL_POINTER;
    *mode = (DeviceMode_t)((device->control & REG_MODE_MASK) >> REG_MODE_POS);
    return STATUS_SUCCESS;
}

Status_t Register_SetCommunication(DeviceRegister_t *device,
                                   uint8_t status)
{
    if (device == NULL) return STATUS_NULL_POINTER;
    if (status > 1U) return STATUS_INVALID_VALUE;
    device->control = ReplaceField(device->control, REG_COMM_MASK,
                                   status ? REG_COMM_MASK : 0U);
    return STATUS_SUCCESS;
}

Status_t Register_SetFaults(DeviceRegister_t *device,
                            uint32_t faults)
{
    if (device == NULL) return STATUS_NULL_POINTER;
    if ((faults & ~REG_PROTECTION_MASK) != 0U)
        return STATUS_INVALID_MASK;

    uint32_t reg = device->control;
    bool was_active = (reg & REG_PROTECTION_MASK) != 0U;

    /* Replace the complete protection field and combined flag. */
    reg = ReplaceField(reg, REG_PROTECTION_MASK | REG_FAULT_MASK,
                       faults | (faults != 0U ? REG_FAULT_MASK : 0U));

    if (faults != 0U)
        reg = ReplaceField(reg, REG_MODE_MASK,
                           (uint32_t)MODE_FAULT << REG_MODE_POS);
    else if (was_active)
        reg = ReplaceField(reg, REG_MODE_MASK,
                           (uint32_t)MODE_IDLE << REG_MODE_POS);

    device->control = reg;
    return STATUS_SUCCESS;
}

Status_t Register_ClearFaults(DeviceRegister_t *device)
{
    return Register_SetFaults(device, 0U);
}

Status_t Register_IsFaultActive(const DeviceRegister_t *device,
                                bool *active)
{
    if (device == NULL || active == NULL) return STATUS_NULL_POINTER;
    *active = (device->control & REG_FAULT_MASK) != 0U;
    return STATUS_SUCCESS;
}

Status_t Register_GetValue(const DeviceRegister_t *device,
                           uint32_t *value)
{
    if (device == NULL || value == NULL) return STATUS_NULL_POINTER;
    *value = device->control;
    return STATUS_SUCCESS;
}

void Register_Print(const DeviceRegister_t *device)
{
    if (device == NULL) return;
    static const char *const names[] = {"IDLE", "RUNNING", "STANDBY", "FAULT"};
    uint32_t reg = device->control;
    printf("Device Enabled  : %s\n", reg & REG_ENABLE_MASK ? "YES" : "NO");
    printf("Operating Mode  : %s\n", names[(reg & REG_MODE_MASK) >> REG_MODE_POS]);
    printf("Communication   : %s\n", reg & REG_COMM_MASK ? "OK" : "NOT OK");
    printf("Overtemperature : %s\n", reg & REG_OVERTEMP_MASK ? "YES" : "NO");
    printf("Overcurrent     : %s\n", reg & REG_OVERCURRENT_MASK ? "YES" : "NO");
    printf("Undervoltage    : %s\n", reg & REG_UNDERVOLT_MASK ? "YES" : "NO");
    printf("Fault Active    : %s\n", reg & REG_FAULT_MASK ? "YES" : "NO");
    printf("Register Value  : 0x%08" PRIX32 "\n", reg);
}

#define CHECK(c) do { \
    if (!(c)) { \
        fprintf(stderr, "Test failed at line %d: %s\n", __LINE__, #c); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

static void Register_Test(void)
{
    DeviceRegister_t d = {UINT32_C(0xA5A50009)};
    DeviceMode_t mode = MODE_IDLE;
    bool active = false;
    uint32_t value = 0U;

    /* Test all 8 protection combinations, preserving reserved bits. */
    for (uint32_t i = 0U; i < 8U; ++i)
    {
        CHECK(Register_SetMode(&d, MODE_RUNNING) == STATUS_SUCCESS);
        CHECK(Register_SetFaults(&d, i << 4U) == STATUS_SUCCESS);
        CHECK(Register_IsFaultActive(&d, &active) == STATUS_SUCCESS);
        CHECK(active == (i != 0U));
        CHECK(Register_GetMode(&d, &mode) == STATUS_SUCCESS);
        CHECK(mode == (i != 0U ? MODE_FAULT : MODE_RUNNING));
        CHECK((d.control & REG_PROTECTION_MASK) == (i << 4U));
        CHECK((d.control & REG_RESERVED_MASK) == UINT32_C(0xA5A50000));
        CHECK((d.control & (REG_ENABLE_MASK | REG_COMM_MASK)) == 9U);
        if (active)
        {
            uint32_t saved = d.control;
            CHECK(Register_SetMode(&d, MODE_RUNNING) == STATUS_INVALID_MODE);
            CHECK(d.control == saved);
        }
        CHECK(Register_ClearFaults(&d) == STATUS_SUCCESS);
        CHECK(Register_GetMode(&d, &mode) == STATUS_SUCCESS);
        CHECK(mode == (i != 0U ? MODE_IDLE : MODE_RUNNING));
        CHECK((d.control & (REG_PROTECTION_MASK | REG_FAULT_MASK)) == 0U);
    }

    CHECK(Register_SetEnabled(&d, 0U) == STATUS_SUCCESS);
    CHECK(Register_SetCommunication(&d, 0U) == STATUS_SUCCESS);
    CHECK(Register_SetMode(&d, MODE_STANDBY) == STATUS_SUCCESS);
    CHECK(d.control == UINT32_C(0xA5A50004));
    CHECK(Register_GetValue(&d, &value) == STATUS_SUCCESS);
    uint32_t saved = value;

    CHECK(Register_SetMode(&d, (DeviceMode_t)4) == STATUS_INVALID_MODE);
    CHECK(Register_SetEnabled(&d, 2U) == STATUS_INVALID_VALUE);
    CHECK(Register_SetCommunication(&d, 2U) == STATUS_INVALID_VALUE);
    CHECK(Register_SetFaults(&d, REG_RESERVED_MASK) == STATUS_INVALID_MASK);
    CHECK(Register_SetFaults(&d, REG_FAULT_MASK) == STATUS_INVALID_MASK);
    CHECK(d.control == saved);

    CHECK(Register_Init(NULL) == STATUS_NULL_POINTER);
    CHECK(Register_SetEnabled(NULL, 1U) == STATUS_NULL_POINTER);
    CHECK(Register_SetCommunication(NULL, 1U) == STATUS_NULL_POINTER);
    CHECK(Register_SetMode(NULL, MODE_IDLE) == STATUS_NULL_POINTER);
    CHECK(Register_GetMode(NULL, &mode) == STATUS_NULL_POINTER);
    CHECK(Register_GetMode(&d, NULL) == STATUS_NULL_POINTER);
    CHECK(Register_SetFaults(NULL, 0U) == STATUS_NULL_POINTER);
    CHECK(Register_ClearFaults(NULL) == STATUS_NULL_POINTER);
    CHECK(Register_IsFaultActive(NULL, &active) == STATUS_NULL_POINTER);
    CHECK(Register_IsFaultActive(&d, NULL) == STATUS_NULL_POINTER);
    CHECK(Register_GetValue(NULL, &value) == STATUS_NULL_POINTER);
    CHECK(Register_GetValue(&d, NULL) == STATUS_NULL_POINTER);
    CHECK(value == saved && mode == MODE_IDLE && active);
    CHECK(d.control == saved);
    Register_Print(NULL);
}

int main(void)
{
    DeviceRegister_t device = {0U};
    uint32_t value;
    DeviceMode_t mode;

    puts("--- Portable Bitmask-Based Register Structures ---");
    CHECK(Register_Init(&device) == STATUS_SUCCESS);
    CHECK(Register_GetValue(&device, &value) == STATUS_SUCCESS && value == 0U);
    CHECK(Register_GetMode(&device, &mode) == STATUS_SUCCESS && mode == MODE_IDLE);
    puts("\n--- Register Initialization ---");
    printf("Register Value: 0x%08" PRIX32 "\n", value);
    puts("Operating Mode: IDLE");

    CHECK(Register_SetEnabled(&device, 1U) == STATUS_SUCCESS);
    CHECK(Register_SetMode(&device, MODE_RUNNING) == STATUS_SUCCESS);
    CHECK(Register_SetCommunication(&device, 1U) == STATUS_SUCCESS);
    CHECK(device.control == UINT32_C(0x0B));
    puts("\n--- Device Configuration ---");
    Register_Print(&device);

    CHECK(Register_SetFaults(&device, REG_OVERTEMP_MASK | REG_OVERCURRENT_MASK)
          == STATUS_SUCCESS);
    CHECK(device.control == UINT32_C(0xBF));
    puts("\n--- Protection Fault Simulation ---");
    Register_Print(&device);

    CHECK(Register_ClearFaults(&device) == STATUS_SUCCESS);
    CHECK(device.control == UINT32_C(0x09));
    puts("\n--- Fault Recovery ---");
    Register_Print(&device);

    /* Inject a simulated reserved-bit pattern. */
    device.control |= UINT32_C(0xA5A50000);
    uint32_t before = device.control;
    CHECK(Register_SetMode(&device, MODE_RUNNING) == STATUS_SUCCESS);
    CHECK(device.control == UINT32_C(0xA5A5000B));
    CHECK((before & REG_RESERVED_MASK) == (device.control & REG_RESERVED_MASK));
    puts("\n--- Reserved Bit Preservation ---");
    printf("Original Register: 0x%08" PRIX32 "\n", before);
    printf("Updated Register : 0x%08" PRIX32 "\n", device.control);
    puts("Reserved Bits    : PRESERVED");

    Register_Test();
    puts("\nAll register checks: PASSED");
    puts("Register Management Status: COMPLETED");
    return EXIT_SUCCESS;
}
