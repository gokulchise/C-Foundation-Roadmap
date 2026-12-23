/*

Exercise 150: 
	Advanced Structure Pointers and Function Interfaces
Difficulty: 
	Advanced
Concepts: 
	Structure pointers, pointer-to-pointer, const correctness, input/output parameters, structure copying and defensive API design.


1. Objective
	Develop a device configuration management system using structure pointers and reusable function interfaces to initialize, access, modify, copy and compare device configurations safely.

*/

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <inttypes.h>
#include <stdlib.h>

#define DEVICE_COUNT    3U
#define MAX_DEVICE_ID   255U
#define MIN_INTERVAL_MS 10U
#define MAX_INTERVAL_MS 10000U
#define ADC_MAX_VALUE   4095U

typedef struct
{
    uint8_t device_id;
    uint32_t sample_interval_ms;
    uint16_t alarm_threshold;
    bool enabled;
} DeviceConfig_t;

typedef enum
{
    STATUS_SUCCESS,
    STATUS_NULL_POINTER,
    STATUS_INVALID_ID,
    STATUS_INVALID_INTERVAL,
    STATUS_INVALID_THRESHOLD,
    STATUS_DEVICE_NOT_FOUND,
    STATUS_DUPLICATE_ID
} Status_t;

Status_t Device_Validate(const DeviceConfig_t *config)
{
    if (config == NULL)
        return STATUS_NULL_POINTER;
    /* uint8_t already limits the maximum ID to 255. */
    if (config->device_id == 0U)
        return STATUS_INVALID_ID;
    if (config->sample_interval_ms < MIN_INTERVAL_MS ||
        config->sample_interval_ms > MAX_INTERVAL_MS)
        return STATUS_INVALID_INTERVAL;
    if (config->alarm_threshold > ADC_MAX_VALUE)
        return STATUS_INVALID_THRESHOLD;
    return STATUS_SUCCESS;
}

Status_t Device_Copy(const DeviceConfig_t *source,
                     DeviceConfig_t *destination)
{
    if (destination == NULL)
        return STATUS_NULL_POINTER;
    Status_t status = Device_Validate(source);
    if (status != STATUS_SUCCESS)
        return status;
    *destination = *source;
    return STATUS_SUCCESS;
}

Status_t Device_Init(DeviceConfig_t *device,
                     const DeviceConfig_t *config)
{
    return Device_Copy(config, device);
}

Status_t Device_GetConfig(const DeviceConfig_t *device,
                          DeviceConfig_t *config)
{
    return Device_Copy(device, config);
}

Status_t Device_Find(DeviceConfig_t *devices, size_t count,
                     uint8_t device_id, DeviceConfig_t **result)
{
    if (devices == NULL || result == NULL)
        return STATUS_NULL_POINTER;
    if (device_id == 0U)
        return STATUS_INVALID_ID;

    DeviceConfig_t *found = NULL;
    for (size_t i = 0U; i < count; ++i)
    {
        if (devices[i].device_id == device_id)
        {
            if (found != NULL)
                return STATUS_DUPLICATE_ID;
            found = &devices[i];
        }
    }
    if (found == NULL)
        return STATUS_DEVICE_NOT_FOUND;

    Status_t status = Device_Validate(found);
    if (status != STATUS_SUCCESS)
        return status;
    *result = found;
    return STATUS_SUCCESS;
}

Status_t Device_SetInterval(DeviceConfig_t *device,
                            uint32_t interval_ms)
{
    if (device == NULL)
        return STATUS_NULL_POINTER;
    DeviceConfig_t temp = *device;
    temp.sample_interval_ms = interval_ms;
    return Device_Copy(&temp, device);
}

Status_t Device_SetThreshold(DeviceConfig_t *device,
                             uint16_t threshold)
{
    if (device == NULL)
        return STATUS_NULL_POINTER;
    DeviceConfig_t temp = *device;
    temp.alarm_threshold = threshold;
    return Device_Copy(&temp, device);
}

Status_t Device_Compare(const DeviceConfig_t *a,
                        const DeviceConfig_t *b, bool *equal)
{
    if (a == NULL || b == NULL || equal == NULL)
        return STATUS_NULL_POINTER;
    Status_t status = Device_Validate(a);
    if (status != STATUS_SUCCESS)
        return status;
    status = Device_Validate(b);
    if (status != STATUS_SUCCESS)
        return status;
    *equal = a->device_id == b->device_id &&
             a->sample_interval_ms == b->sample_interval_ms &&
             a->alarm_threshold == b->alarm_threshold &&
             a->enabled == b->enabled;
    return STATUS_SUCCESS;
}

void Device_Print(const DeviceConfig_t *device)
{
    if (Device_Validate(device) != STATUS_SUCCESS)
        return;
    printf("%-5u%-15" PRIu32 "%-12u%s\n",
           (unsigned)device->device_id,
           device->sample_interval_ms,
           (unsigned)device->alarm_threshold,
           device->enabled ? "ENABLED" : "DISABLED");
}

#define CHECK(c) do { \
    if (!(c)) { \
        fprintf(stderr, "Check failed at line %d: %s\n", \
                __LINE__, #c); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

static void Device_Test(void)
{
    DeviceConfig_t d = {1U, 100U, 2000U, true};
    const DeviceConfig_t saved = d;
    DeviceConfig_t bad = d;
    DeviceConfig_t *ptr = &d;
    bool equal = false;

    CHECK(Device_SetInterval(&d, 0U) == STATUS_INVALID_INTERVAL);
    CHECK(Device_SetInterval(&d, 20000U) == STATUS_INVALID_INTERVAL);
    CHECK(Device_SetThreshold(&d, 5000U) == STATUS_INVALID_THRESHOLD);
    bad.device_id = 0U;
    CHECK(Device_Validate(&bad) == STATUS_INVALID_ID);
    CHECK(Device_Init(&d, &bad) == STATUS_INVALID_ID);
    CHECK(Device_Copy(&bad, &d) == STATUS_INVALID_ID);
    CHECK(Device_GetConfig(&bad, &d) == STATUS_INVALID_ID);
    CHECK(Device_Compare(&d, &bad, &equal) == STATUS_INVALID_ID);
    CHECK(!equal);
    CHECK(Device_Compare(&d, &saved, &equal) == STATUS_SUCCESS && equal);

    DeviceConfig_t duplicates[2] = {d, d};
    CHECK(Device_Find(duplicates, 2U, 1U, &ptr) == STATUS_DUPLICATE_ID);
    CHECK(Device_Find(duplicates, 2U, 0U, &ptr) == STATUS_INVALID_ID);
    CHECK(Device_Find(duplicates, 0U, 1U, &ptr) == STATUS_DEVICE_NOT_FOUND);
    CHECK(ptr == &d);

    CHECK(Device_Validate(NULL) == STATUS_NULL_POINTER);
    CHECK(Device_Init(NULL, &d) == STATUS_NULL_POINTER);
    CHECK(Device_Init(&d, NULL) == STATUS_NULL_POINTER);
    CHECK(Device_GetConfig(NULL, &d) == STATUS_NULL_POINTER);
    CHECK(Device_GetConfig(&d, NULL) == STATUS_NULL_POINTER);
    CHECK(Device_Copy(NULL, &d) == STATUS_NULL_POINTER);
    CHECK(Device_Copy(&d, NULL) == STATUS_NULL_POINTER);
    CHECK(Device_SetInterval(NULL, 10U) == STATUS_NULL_POINTER);
    CHECK(Device_SetThreshold(NULL, 0U) == STATUS_NULL_POINTER);
    CHECK(Device_Find(NULL, 1U, 1U, &ptr) == STATUS_NULL_POINTER);
    CHECK(Device_Find(&d, 1U, 1U, NULL) == STATUS_NULL_POINTER);
    CHECK(Device_Compare(NULL, &d, &equal) == STATUS_NULL_POINTER);
    CHECK(Device_Compare(&d, NULL, &equal) == STATUS_NULL_POINTER);
    CHECK(Device_Compare(&d, &d, NULL) == STATUS_NULL_POINTER);
    CHECK(equal && ptr == &d);
    CHECK(Device_Compare(&d, &saved, &equal) == STATUS_SUCCESS && equal);
    Device_Print(NULL);

    CHECK(Device_SetInterval(&d, MIN_INTERVAL_MS) == STATUS_SUCCESS);
    CHECK(d.sample_interval_ms == MIN_INTERVAL_MS);
    CHECK(Device_SetInterval(&d, MAX_INTERVAL_MS) == STATUS_SUCCESS);
    CHECK(d.sample_interval_ms == MAX_INTERVAL_MS);
    CHECK(Device_SetThreshold(&d, 0U) == STATUS_SUCCESS);
    CHECK(d.alarm_threshold == 0U);
    CHECK(Device_SetThreshold(&d, ADC_MAX_VALUE) == STATUS_SUCCESS);
    CHECK(d.alarm_threshold == ADC_MAX_VALUE);
    CHECK(Device_Copy(&d, &d) == STATUS_SUCCESS);
    d.device_id = MAX_DEVICE_ID;
    CHECK(Device_Validate(&d) == STATUS_SUCCESS);
}

int main(void)
{
    const DeviceConfig_t defaults[DEVICE_COUNT] = {
        {1U, 100U, 2000U, true},
        {2U, 500U, 3000U, true},
        {3U, 1000U, 2500U, false}
    };
    DeviceConfig_t devices[DEVICE_COUNT];
    DeviceConfig_t *selected = NULL;
    DeviceConfig_t snapshot, copy;
    bool equal = false;

    puts("--- Original Device Configurations ---");
    puts("ID   Interval(ms)   Threshold   Status");
    for (size_t i = 0U; i < DEVICE_COUNT; ++i)
    {
        CHECK(Device_Init(&devices[i], &defaults[i]) == STATUS_SUCCESS);
        Device_Print(&devices[i]);
    }

    puts("\n--- Device Lookup ---");
    CHECK(Device_Find(devices, DEVICE_COUNT, 2U, &selected) == STATUS_SUCCESS);
    CHECK(selected == &devices[1]);
    CHECK(Device_GetConfig(selected, &snapshot) == STATUS_SUCCESS);
    puts("Search Device ID 2: SUCCESS");
    Device_Print(&snapshot);
    CHECK(Device_Find(devices, DEVICE_COUNT, 5U, &selected) == STATUS_DEVICE_NOT_FOUND);
    CHECK(selected == &devices[1]);
    puts("Search Device ID 5: DEVICE_NOT_FOUND");

    puts("\n--- Configuration Update ---");
    CHECK(Device_SetInterval(selected, 250U) == STATUS_SUCCESS);
    CHECK(Device_SetThreshold(selected, 3200U) == STATUS_SUCCESS);
    printf("Interval : %" PRIu32 " -> %" PRIu32 " ms\n",
           snapshot.sample_interval_ms, selected->sample_interval_ms);
    printf("Threshold: %u -> %u\n", (unsigned)snapshot.alarm_threshold,
           (unsigned)selected->alarm_threshold);

    puts("\n--- Configuration Copy and Comparison ---");
    CHECK(Device_Copy(selected, &copy) == STATUS_SUCCESS);
    Device_Print(&copy);
    CHECK(Device_Compare(selected, &copy, &equal) == STATUS_SUCCESS && equal);
    puts("Device and Copy: EQUAL");
    CHECK(Device_SetInterval(&copy, 1000U) == STATUS_SUCCESS);
    CHECK(Device_Compare(selected, &copy, &equal) == STATUS_SUCCESS && !equal);
    puts("Device and Copy: NOT_EQUAL");
    CHECK(selected->sample_interval_ms == 250U && selected->alarm_threshold == 3200U);

    Device_Test();
    puts("\nAll API checks: PASSED");
    puts("Device Configuration Status: COMPLETED");
    return EXIT_SUCCESS;
}
