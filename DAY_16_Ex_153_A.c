/*

Exercise 153: 
	Bitfields and Compact Data Representation
Difficulty: 
	Advanced
Concepts: 
	Bitfields, compact structures, bit-width limitations, status flags, operating modes and memory optimization.


1. Objective
	Develop a device status management system using C bitfields to represent operating modes, communication status, fault conditions and protection flags while minimizing memory consumption.


*/

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

typedef enum
{
    MODE_IDLE, MODE_RUNNING, MODE_STANDBY, MODE_FAULT
} DeviceMode_t;

typedef struct
{
    uint8_t enabled;
    uint8_t mode;
    uint8_t communication_ok;
    uint8_t overtemperature;
    uint8_t overcurrent;
    uint8_t undervoltage;
    uint8_t fault_active;
} DeviceStatusNormal_t;

typedef struct
{
    unsigned int enabled          : 1;
    unsigned int mode             : 2;
    unsigned int communication_ok : 1;
    unsigned int overtemperature  : 1;
    unsigned int overcurrent      : 1;
    unsigned int undervoltage     : 1;
    unsigned int fault_active     : 1;
} DeviceStatus_t;

typedef enum
{
    STATUS_SUCCESS,
    STATUS_NULL_POINTER,
    STATUS_INVALID_MODE,
    STATUS_INVALID_VALUE
} Status_t;

Status_t Device_Init(DeviceStatus_t *device)
{
    if (device == NULL)
        return STATUS_NULL_POINTER;

    *device = (DeviceStatus_t){0};
    return STATUS_SUCCESS;
}

Status_t Device_SetEnabled(DeviceStatus_t *device, uint8_t enabled)
{
    if (device == NULL)
        return STATUS_NULL_POINTER;
    if (enabled > 1U)
        return STATUS_INVALID_VALUE;

    device->enabled = (enabled != 0U);
    return STATUS_SUCCESS;
}

Status_t Device_SetMode(DeviceStatus_t *device, DeviceMode_t mode)
{
    if (device == NULL)
        return STATUS_NULL_POINTER;

    if (mode != MODE_IDLE && mode != MODE_RUNNING &&
        mode != MODE_STANDBY && mode != MODE_FAULT)
        return STATUS_INVALID_MODE;

    if (device->fault_active && mode != MODE_FAULT)
        return STATUS_INVALID_MODE;

    /* Masking also avoids narrowing warnings for the bitfield. */
    device->mode = (unsigned int)mode & 3U;
    return STATUS_SUCCESS;
}

Status_t Device_SetCommunication(DeviceStatus_t *device, uint8_t status)
{
    if (device == NULL)
        return STATUS_NULL_POINTER;
    if (status > 1U)
        return STATUS_INVALID_VALUE;

    device->communication_ok = (status != 0U);
    return STATUS_SUCCESS;
}

Status_t Device_SetFaults(DeviceStatus_t *device,
                          uint8_t overtemperature,
                          uint8_t overcurrent,
                          uint8_t undervoltage)
{
    if (device == NULL)
        return STATUS_NULL_POINTER;

    if (overtemperature > 1U || overcurrent > 1U ||
        undervoltage > 1U)
        return STATUS_INVALID_VALUE;

    bool was_active = (device->fault_active != 0U);

    device->overtemperature = (overtemperature != 0U);
    device->overcurrent = (overcurrent != 0U);
    device->undervoltage = (undervoltage != 0U);

    device->fault_active = device->overtemperature ||
                           device->overcurrent ||
                           device->undervoltage;

    if (device->fault_active)
        device->mode = MODE_FAULT;
    else if (was_active)
        device->mode = MODE_IDLE;

    return STATUS_SUCCESS;
}

Status_t Device_IsFaultActive(const DeviceStatus_t *device,
                              bool *active)
{
    if (device == NULL || active == NULL)
        return STATUS_NULL_POINTER;

    *active = (device->fault_active != 0U);
    return STATUS_SUCCESS;
}

Status_t Device_ClearFaults(DeviceStatus_t *device)
{
    return Device_SetFaults(device, 0U, 0U, 0U);
}

static const char *ModeName(DeviceMode_t mode)
{
    switch (mode)
    {
        case MODE_IDLE:    return "IDLE";
        case MODE_RUNNING: return "RUNNING";
        case MODE_STANDBY: return "STANDBY";
        case MODE_FAULT:   return "FAULT";
        default:           return "UNKNOWN";
    }
}

void Device_PrintStatus(const DeviceStatus_t *device)
{
    if (device == NULL)
        return;

    printf("Enabled          : %s\n", device->enabled ? "YES" : "NO");
    printf("Operating Mode   : %s\n", ModeName((DeviceMode_t)device->mode));
    printf("Communication    : %s\n", device->communication_ok ? "OK" : "NOT OK");
    printf("Overtemperature  : %s\n", device->overtemperature ? "YES" : "NO");
    printf("Overcurrent      : %s\n", device->overcurrent ? "YES" : "NO");
    printf("Undervoltage     : %s\n", device->undervoltage ? "YES" : "NO");
    printf("Fault Active     : %s\n", device->fault_active ? "YES" : "NO");
}

void Device_CompareMemory(void)
{
    size_t normal = sizeof(DeviceStatusNormal_t);
    size_t compact = sizeof(DeviceStatus_t);

    printf("Normal Structure : %zu bytes\n", normal);
    printf("Bitfield Structure: %zu bytes\n", compact);
    puts("Declared Bit Width: 8 bits");

    if (normal >= compact)
    {
        printf("Memory Saved     : %zu bytes\n", normal - compact);
        printf("Memory Reduction : %.2f%%\n",
               100.0 * (double)(normal - compact) / (double)normal);
    }
    else
        printf("Memory Increase  : %zu bytes\n", compact - normal);
}

#define CHECK(c) do { \
    if (!(c)) { \
        fprintf(stderr, "Check failed at line %d: %s\n", __LINE__, #c); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

/* Compare logical fields, not padding bytes. */
static bool Device_Equal(DeviceStatus_t a, DeviceStatus_t b)
{
    return a.enabled == b.enabled && a.mode == b.mode &&
           a.communication_ok == b.communication_ok &&
           a.overtemperature == b.overtemperature &&
           a.overcurrent == b.overcurrent &&
           a.undervoltage == b.undervoltage &&
           a.fault_active == b.fault_active;
}

static void Device_Test(void)
{
    DeviceStatus_t d;
    bool active = true;
    CHECK(Device_Init(&d) == STATUS_SUCCESS);
    CHECK(Device_Equal(d, (DeviceStatus_t){0}));
    CHECK(Device_IsFaultActive(&d, &active) == STATUS_SUCCESS && !active);
    CHECK(Device_SetEnabled(&d, 1U) == STATUS_SUCCESS);
    CHECK(Device_SetCommunication(&d, 1U) == STATUS_SUCCESS);
    CHECK(Device_SetMode(&d, MODE_STANDBY) == STATUS_SUCCESS);
    CHECK(Device_ClearFaults(&d) == STATUS_SUCCESS && d.mode == MODE_STANDBY);

    /* Exercise all eight possible protection flag combinations. */
    for (unsigned int i = 0U; i < 8U; ++i)
    {
        CHECK(Device_SetFaults(&d, (uint8_t)(i & 1U),
                               (uint8_t)((i >> 1U) & 1U),
                               (uint8_t)((i >> 2U) & 1U)) == STATUS_SUCCESS);
        CHECK(d.overtemperature == (i & 1U));
        CHECK(d.overcurrent == ((i >> 1U) & 1U));
        CHECK(d.undervoltage == ((i >> 2U) & 1U));
        CHECK(Device_IsFaultActive(&d, &active) == STATUS_SUCCESS);
        CHECK(active == (i != 0U));
        CHECK(d.enabled && d.communication_ok);
        if (active)
        {
            CHECK(d.mode == MODE_FAULT);
            DeviceStatus_t saved = d;
            CHECK(Device_SetMode(&d, MODE_RUNNING) == STATUS_INVALID_MODE);
            CHECK(Device_Equal(d, saved));
        }
        CHECK(Device_ClearFaults(&d) == STATUS_SUCCESS);
        CHECK(!d.fault_active && !d.overtemperature && !d.overcurrent && !d.undervoltage);
        if (active)
            CHECK(d.mode == MODE_IDLE);
    }

    DeviceStatus_t saved = d;
    CHECK(Device_SetEnabled(&d, 2U) == STATUS_INVALID_VALUE);
    CHECK(Device_SetCommunication(&d, 2U) == STATUS_INVALID_VALUE);
    CHECK(Device_SetMode(&d, (DeviceMode_t)4) == STATUS_INVALID_MODE);
    CHECK(Device_SetFaults(&d, 2U, 0U, 0U) == STATUS_INVALID_VALUE);
    CHECK(Device_SetFaults(&d, 1U, 2U, 0U) == STATUS_INVALID_VALUE);
    CHECK(Device_SetFaults(&d, 1U, 0U, 2U) == STATUS_INVALID_VALUE);
    CHECK(Device_Equal(d, saved));

    CHECK(Device_Init(NULL) == STATUS_NULL_POINTER);
    CHECK(Device_SetEnabled(NULL, 0U) == STATUS_NULL_POINTER);
    CHECK(Device_SetMode(NULL, MODE_IDLE) == STATUS_NULL_POINTER);
    CHECK(Device_SetCommunication(NULL, 0U) == STATUS_NULL_POINTER);
    CHECK(Device_SetFaults(NULL, 0U, 0U, 0U) == STATUS_NULL_POINTER);
    CHECK(Device_ClearFaults(NULL) == STATUS_NULL_POINTER);
    active = true;
    CHECK(Device_IsFaultActive(NULL, &active) == STATUS_NULL_POINTER && active);
    CHECK(Device_IsFaultActive(&d, NULL) == STATUS_NULL_POINTER);
    Device_PrintStatus(NULL);
    CHECK(Device_Equal(d, saved));
}

int main(void)
{
    DeviceStatus_t device;
    bool active = false;

    puts("--- Bitfields and Compact Data Representation ---");
    CHECK(Device_Init(&device) == STATUS_SUCCESS);
    puts("Device Initialization: SUCCESS");

    puts("\n--- Initial Device Status ---");
    Device_PrintStatus(&device);

    CHECK(Device_SetEnabled(&device, 1U) == STATUS_SUCCESS);
    CHECK(Device_SetMode(&device, MODE_RUNNING) == STATUS_SUCCESS);
    CHECK(Device_SetCommunication(&device, 1U) == STATUS_SUCCESS);
    puts("\n--- Device Configuration ---");
    Device_PrintStatus(&device);

    CHECK(Device_SetFaults(&device, 1U, 1U, 0U) == STATUS_SUCCESS);
    CHECK(Device_IsFaultActive(&device, &active) == STATUS_SUCCESS && active);
    puts("\n--- Fault Simulation ---");
    Device_PrintStatus(&device);

    CHECK(Device_ClearFaults(&device) == STATUS_SUCCESS);
    CHECK(Device_IsFaultActive(&device, &active) == STATUS_SUCCESS && !active);
    CHECK(device.mode == MODE_IDLE);
    puts("\n--- Fault Recovery ---");
    puts("Fault Clear      : SUCCESS");
    Device_PrintStatus(&device);

    puts("\n--- Memory Comparison ---");
    Device_CompareMemory();

    Device_Test();
    puts("\nAll bitfield checks: PASSED");
    puts("Bitfield Management Status: COMPLETED");
    return EXIT_SUCCESS;
}
