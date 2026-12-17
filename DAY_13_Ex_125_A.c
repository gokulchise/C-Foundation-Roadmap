#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <assert.h>

/* Initialized data: .data */
uint32_t system_clock = 16000000U;

uint16_t initialized_buffer[4] = {
    100U, 200U, 300U, 400U
};

/* Zero-initialized data: .bss */
uint8_t rx_buffer[128];
uint8_t tx_buffer[256];

static uint32_t error_count;

/* Read-only data: .rodata */
const uint16_t lookup_table[5] = {
    10U, 20U, 30U, 40U, 50U
};

const char firmware_version[] = "V1.0.0";

/* Calculate individual section object sizes */
#define DATA_SIZE \
    (sizeof(system_clock) + sizeof(initialized_buffer))

#define BSS_SIZE \
    (sizeof(rx_buffer) + sizeof(tx_buffer) + \
     sizeof(error_count))

#define RODATA_SIZE \
    (sizeof(lookup_table) + sizeof(firmware_version))

/* Display expected memory sections */
void Memory_PrintSections(void)
{
    puts("Expected sections: .text, .rodata, .data, .bss");
    puts("Confirm actual placement using the linker map and nm.");
}

/* Macro to display object sizes */
#define PRINT_OBJECT(obj, section) \
    printf("%-23s %4zu B    %s\n", \
           #obj, sizeof(obj), section)

/* Display individual object sizes */
void Memory_PrintObjectSizes(void)
{
    puts("\nObject                  Size       Section");
    puts("------------------------------------------");

    PRINT_OBJECT(system_clock, ".data");
    PRINT_OBJECT(initialized_buffer, ".data");
    PRINT_OBJECT(rx_buffer, ".bss");
    PRINT_OBJECT(tx_buffer, ".bss");
    PRINT_OBJECT(error_count, ".bss");
    PRINT_OBJECT(lookup_table, ".rodata");
    PRINT_OBJECT(firmware_version, ".rodata");
}

/* Macro to display object addresses */
#define PRINT_ADDRESS(obj) \
    printf("%-23s %p\n", #obj, (void *)&(obj))

/* Display object addresses */
void Memory_PrintAddresses(void)
{
    puts("\n--- Object Addresses ---");

    PRINT_ADDRESS(system_clock);
    PRINT_ADDRESS(initialized_buffer);
    PRINT_ADDRESS(rx_buffer);
    PRINT_ADDRESS(tx_buffer);
    PRINT_ADDRESS(error_count);
    PRINT_ADDRESS(lookup_table);
    PRINT_ADDRESS(firmware_version);
}

/* Calculate memory requirements */
void Memory_CalculateUsage(void)
{
    puts("\n--- Declared Object Memory Summary ---\n");

    printf("Initialized Data       : %zu bytes\n",
           DATA_SIZE);

    printf("Uninitialized Data     : %zu bytes\n",
           BSS_SIZE);

    printf("Read-Only Data         : %zu bytes\n",
           RODATA_SIZE);

    printf("Total Declared Data    : %zu bytes\n",
           DATA_SIZE + BSS_SIZE + RODATA_SIZE);

    puts("\n--- Embedded Memory Estimation ---\n");

    printf("Flash Data Requirement : %zu bytes\n",
           DATA_SIZE + RODATA_SIZE);

    printf("Static RAM Requirement : %zu bytes\n",
           DATA_SIZE + BSS_SIZE);
}

/* Example processing function: .text */
void System_Process(void)
{
    rx_buffer[0] = 42U;

    tx_buffer[0] = rx_buffer[0];

    if (error_count < UINT32_MAX)
        ++error_count;
}

/* Main function */
int main(void)
{
    puts("--- Memory Sections and Linker Map Analysis ---\n");

    /* 1. Memory section analysis */
    Memory_PrintSections();
    Memory_PrintObjectSizes();
    Memory_PrintAddresses();
    Memory_CalculateUsage();

    /* 2. Verification */
    puts("\n--- Verification ---\n");

    /* Verify declared object sizes */
    assert(DATA_SIZE == 12U &&
           BSS_SIZE == 388U &&
           RODATA_SIZE == 17U);

    assert(system_clock == 16000000U &&
           initialized_buffer[3] == 400U);

    puts("Object Size Test          : PASSED");

    /* Verify zero initialization */
    for (size_t i = 0U; i < sizeof(rx_buffer); ++i)
        assert(rx_buffer[i] == 0U);

    for (size_t i = 0U; i < sizeof(tx_buffer); ++i)
        assert(tx_buffer[i] == 0U);

    assert(error_count == 0U);

    puts("Zero Initialization Test  : PASSED");

    /* Verify memory calculations */
    assert(DATA_SIZE + BSS_SIZE + RODATA_SIZE == 417U);

    assert(DATA_SIZE + RODATA_SIZE == 29U);

    assert(DATA_SIZE + BSS_SIZE == 400U);

    puts("Memory Calculation Test   : PASSED");

    /* Verify runtime processing */
    System_Process();

    assert(rx_buffer[0] == 42U &&
           tx_buffer[0] == 42U &&
           error_count == 1U);

    puts("System Processing Test    : PASSED");

    puts("\nMemory Analysis Status: COMPLETED");

    return 0;
}