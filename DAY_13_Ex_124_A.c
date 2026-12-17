
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <assert.h>

/* Original structure */
typedef struct
{
    uint8_t  device_id;
    uint32_t timestamp;
    uint8_t  status;
    uint16_t temperature;
    uint32_t counter;

} SensorData_t;

/* Optimized structure */
typedef struct
{
    uint32_t timestamp;
    uint32_t counter;
    uint16_t temperature;
    uint8_t  device_id;
    uint8_t  status;

} SensorDataOptimized_t;

/* Total size of individual members */
#define DATA_SIZE (2U * sizeof(uint32_t) + \
                   sizeof(uint16_t) +     \
                   2U * sizeof(uint8_t))

/* Display member name, offset and size */
#define PRINT_MEMBER(type, member) \
    printf("%-15s %-9zu %zu\n", #member, \
           offsetof(type, member), \
           sizeof(((type *)0)->member))

/* Analyze original structure */
void Structure_AnalyzeOriginal(void)
{
    puts("--- Original Structure ---\n");

    printf("Structure Size      : %zu bytes\n",
           sizeof(SensorData_t));

    printf("Structure Alignment : %zu bytes\n\n",
           _Alignof(SensorData_t));

    puts("Member          Offset    Size");

    PRINT_MEMBER(SensorData_t, device_id);
    PRINT_MEMBER(SensorData_t, timestamp);
    PRINT_MEMBER(SensorData_t, status);
    PRINT_MEMBER(SensorData_t, temperature);
    PRINT_MEMBER(SensorData_t, counter);

    printf("\nActual Data Size    : %zu bytes\n",
           DATA_SIZE);

    printf("Total Padding       : %zu bytes\n",
           sizeof(SensorData_t) - DATA_SIZE);
}

/* Analyze optimized structure */
void Structure_AnalyzeOptimized(void)
{
    puts("\n--- Optimized Structure ---\n");

    printf("Structure Size      : %zu bytes\n",
           sizeof(SensorDataOptimized_t));

    printf("Structure Alignment : %zu bytes\n\n",
           _Alignof(SensorDataOptimized_t));

    puts("Member          Offset    Size");

    PRINT_MEMBER(SensorDataOptimized_t, timestamp);
    PRINT_MEMBER(SensorDataOptimized_t, counter);
    PRINT_MEMBER(SensorDataOptimized_t, temperature);
    PRINT_MEMBER(SensorDataOptimized_t, device_id);
    PRINT_MEMBER(SensorDataOptimized_t, status);

    printf("\nActual Data Size    : %zu bytes\n",
           DATA_SIZE);

    printf("Total Padding       : %zu bytes\n",
           sizeof(SensorDataOptimized_t) - DATA_SIZE);
}

/* Calculate memory requirements safely */
static bool CalculateMemory(size_t count,
                            size_t *original,
                            size_t *optimized)
{
    /* Prevent multiplication overflow */
    if (count > SIZE_MAX / sizeof(SensorData_t) ||
        count > SIZE_MAX / sizeof(SensorDataOptimized_t))
    {
        return false;
    }

    *original = count * sizeof(SensorData_t);

    *optimized = count * sizeof(SensorDataOptimized_t);

    return true;
}

/* Compare memory consumption */
void Structure_Compare(size_t count)
{
    size_t original = 0U, optimized = 0U;

    if (!CalculateMemory(count, &original, &optimized))
    {
        puts("Memory size overflow");
        return;
    }

    puts("\n--- Memory Comparison ---\n");

    printf("Number of Objects   : %zu\n", count);
    printf("Original Memory     : %zu bytes\n", original);
    printf("Optimized Memory    : %zu bytes\n", optimized);

    if (optimized <= original)
    {
        size_t saved = original - optimized;

        double reduction = original == 0U ? 0.0 :
                           (double)saved /
                           (double)original * 100.0;

        printf("Memory Saved        : %zu bytes\n", saved);
        printf("Memory Reduction    : %.2f%%\n", reduction);
    }
    else
    {
        printf("Additional Memory   : %zu bytes\n",
               optimized - original);
    }
}

/* Main function */
int main(void)
{
    const SensorData_t a = {
        .device_id = 1U,
        .timestamp = 123456U,
        .status = 1U,
        .temperature = 2500U,
        .counter = 100U
    };

    const SensorDataOptimized_t b = {
        .timestamp = a.timestamp,
        .counter = a.counter,
        .temperature = a.temperature,
        .device_id = a.device_id,
        .status = a.status
    };

    puts("--- Structure Padding and Memory Alignment ---\n");

    /* 1. Structure analysis */
    Structure_AnalyzeOriginal();
    Structure_AnalyzeOptimized();

    /* 2. Memory comparison */
    Structure_Compare(1000U);

    /* 3. Verification */
    puts("\n--- Verification ---\n");

    /* Verify identical member values */
    assert(a.device_id == b.device_id &&
           a.timestamp == b.timestamp &&
           a.status == b.status &&
           a.temperature == b.temperature &&
           a.counter == b.counter);

    puts("Member Value Test   : PASSED");

    /* Verify size and alignment */
    assert(sizeof(a) >= DATA_SIZE &&
           sizeof(b) >= DATA_SIZE);

    assert(sizeof(a) % _Alignof(SensorData_t) == 0U);

    assert(sizeof(b) %
           _Alignof(SensorDataOptimized_t) == 0U);

    puts("Padding Analysis    : PASSED");

    /* Verify memory calculations */
    size_t original = 0U, optimized = 0U;

    assert(CalculateMemory(1000U, &original, &optimized));

    assert(original == 1000U * sizeof(a));
    assert(optimized == 1000U * sizeof(b));

    puts("Memory Savings Test : PASSED");

    /* Zero object count test */
    assert(CalculateMemory(0U, &original, &optimized));

    assert(original == 0U && optimized == 0U);

    puts("Zero Count Test     : PASSED");

    /* Integer overflow test */
    assert(!CalculateMemory(SIZE_MAX,
                            &original, &optimized));

    assert(original == 0U && optimized == 0U);

    puts("Overflow Test       : PASSED");

    puts("\nStructure Analysis Status: COMPLETED");

    return 0;
}