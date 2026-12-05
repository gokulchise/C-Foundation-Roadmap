
#include <stdio.h>
#include <stdint.h>

/* Register flag definitions */
#define STATUS_READY             (1U << 0U)
#define STATUS_RUNNING           (1U << 1U)
#define STATUS_OVERCURRENT       (1U << 2U)
#define STATUS_OVERTEMPERATURE   (1U << 3U)
#define STATUS_UNDERVOLTAGE      (1U << 4U)
#define STATUS_COMM_OK           (1U << 5U)
#define STATUS_OVERLOAD          (1U << 6U)
#define STATUS_RESERVED          (1U << 7U)

/* Combined fault mask */
#define FAULT_MASK  (STATUS_OVERCURRENT     | \
                     STATUS_OVERTEMPERATURE | \
                     STATUS_UNDERVOLTAGE    | \
                     STATUS_OVERLOAD)

/* Detect all changed flags */
uint8_t GetChangedFlags(uint8_t previous, uint8_t current)
{
    return (uint8_t)(previous ^ current);
}

/* Detect 0 to 1 transitions */
uint8_t GetRisingFlags(uint8_t previous, uint8_t current)
{
    return (uint8_t)(GetChangedFlags(previous, current) & current);
}

/* Detect 1 to 0 transitions */
uint8_t GetFallingFlags(uint8_t previous, uint8_t current)
{
    return (uint8_t)(GetChangedFlags(previous, current) & previous);
}

/* Detect unchanged flags */
uint8_t GetUnchangedFlags(uint8_t previous, uint8_t current)
{
    return (uint8_t)~GetChangedFlags(previous, current);
}

/* Detect unchanged active flags (1 to 1) */
uint8_t GetUnchangedActiveFlags(uint8_t previous, uint8_t current)
{
    return (uint8_t)(previous & current);
}

/* Detect unchanged inactive flags (0 to 0) */
uint8_t GetUnchangedInactiveFlags(uint8_t previous, uint8_t current)
{
    return (uint8_t)~(previous | current);
}

/* Detect newly activated faults */
uint8_t GetNewFaults(uint8_t previous, uint8_t current)
{
    return (uint8_t)(GetRisingFlags(previous, current) & FAULT_MASK);
}

/* Detect recently cleared faults */
uint8_t GetClearedFaults(uint8_t previous, uint8_t current)
{
    return (uint8_t)(GetFallingFlags(previous, current) & FAULT_MASK);
}

/* Display individual fault events */
void PrintFaultEvents(uint8_t faults, const char *event)
{
    if ((faults & STATUS_OVERCURRENT) != 0U)
    {
        printf("Overcurrent Fault %s\n", event);
    }

    if ((faults & STATUS_OVERTEMPERATURE) != 0U)
    {
        printf("Overtemperature Fault %s\n", event);
    }

    if ((faults & STATUS_UNDERVOLTAGE) != 0U)
    {
        printf("Undervoltage Fault %s\n", event);
    }

    if ((faults & STATUS_OVERLOAD) != 0U)
    {
        printf("Motor Overload Fault %s\n", event);
    }

    if ((faults & FAULT_MASK) == 0U)
    {
        printf("No Fault Events\n");
    }
}

/* Main function */
int main(void)
{
    uint8_t previous_status = 0x35U;
    uint8_t current_status  = 0x6AU;

    uint8_t changed = GetChangedFlags(previous_status, current_status);
    uint8_t rising  = GetRisingFlags(previous_status, current_status);
    uint8_t falling = GetFallingFlags(previous_status, current_status);

    uint8_t unchanged =
        GetUnchangedFlags(previous_status, current_status);

    uint8_t unchanged_active =
        GetUnchangedActiveFlags(previous_status, current_status);

    uint8_t unchanged_inactive =
        GetUnchangedInactiveFlags(previous_status, current_status);

    uint8_t new_faults =
        GetNewFaults(previous_status, current_status);

    uint8_t cleared_faults =
        GetClearedFaults(previous_status, current_status);

    printf("Previous Status          : 0x%02X\n",
           (unsigned int)previous_status);

    printf("Current Status           : 0x%02X\n",
           (unsigned int)current_status);

    printf("\nChanged Flags            : 0x%02X\n",
           (unsigned int)changed);

    printf("Rising Flags             : 0x%02X\n",
           (unsigned int)rising);

    printf("Falling Flags            : 0x%02X\n",
           (unsigned int)falling);

    printf("\nUnchanged Flags          : 0x%02X\n",
           (unsigned int)unchanged);

    printf("Unchanged Active Flags   : 0x%02X\n",
           (unsigned int)unchanged_active);

    printf("Unchanged Inactive Flags : 0x%02X\n",
           (unsigned int)unchanged_inactive);

    printf("\nNew Faults               : 0x%02X\n",
           (unsigned int)new_faults);

    printf("Cleared Faults           : 0x%02X\n",
           (unsigned int)cleared_faults);

    printf("\nNew Fault Events:\n");
    PrintFaultEvents(new_faults, "Detected");

    printf("\nCleared Fault Events:\n");
    PrintFaultEvents(cleared_faults, "Cleared");

    return 0;
}

