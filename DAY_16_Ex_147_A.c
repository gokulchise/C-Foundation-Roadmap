/*

Exercise 147: Structure Memory Layout, Alignment and Padding
Difficulty: Intermediate to Advanced
Concepts: sizeof(), _Alignof(), offsetof(), internal padding, trailing padding and memory optimization.

1. Objective
Develop a C program to analyze structure memory layout, identify padding bytes and optimize memory consumption by rearranging structure members.

*/

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>

#define SENSOR_COUNT 100U

/* Original structure */
typedef struct
{
    uint8_t  sensor_id;
    uint32_t timestamp;
    uint16_t adc_value;
    uint8_t  status;
    uint32_t sample_count;

} SensorData_t;

/* Optimized structure */
typedef struct
{
    uint32_t timestamp;
    uint32_t sample_count;
    uint16_t adc_value;
    uint8_t  sensor_id;
    uint8_t  status;

} SensorDataOptimized_t;

/* Structure member information */
typedef struct
{
    const char *name;
    size_t size;
    size_t offset;
    size_t alignment;

} MemberInfo_t;

/* Extract member information */
#define MEMBER(T, m, M) \
    {#m, sizeof(((T *)0)->m), offsetof(T, m), _Alignof(M)}

/* Original structure member information */
static const MemberInfo_t original[] = {
    MEMBER(SensorData_t, sensor_id, uint8_t),
    MEMBER(SensorData_t, timestamp, uint32_t),
    MEMBER(SensorData_t, adc_value, uint16_t),
    MEMBER(SensorData_t, status, uint8_t),
    MEMBER(SensorData_t, sample_count, uint32_t)
};

/* Optimized structure member information */
static const MemberInfo_t optimized[] = {
    MEMBER(SensorDataOptimized_t, timestamp, uint32_t),
    MEMBER(SensorDataOptimized_t, sample_count, uint32_t),
    MEMBER(SensorDataOptimized_t, adc_value, uint16_t),
    MEMBER(SensorDataOptimized_t, sensor_id, uint8_t),
    MEMBER(SensorDataOptimized_t, status, uint8_t)
};

#define COUNT(a) (sizeof(a) / sizeof((a)[0]))

/* Always-active verification macro */
#define CHECK(c) do { \
    if (!(c)) { \
        fprintf(stderr, "Test failed: %s (line %d)\n", #c, __LINE__); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

/* Common structure layout analysis */
static void Structure_PrintLayout(
    const MemberInfo_t *members,
    size_t count, size_t size,
    size_t alignment)
{
    size_t data = 0U, internal = 0U, end = 0U;

    printf("%-16s%-8s%s\n", "Member", "Size", "Offset");

    for (size_t i = 0U; i < count; ++i)
    {
        const MemberInfo_t *m = &members[i];

        /* Validate member boundaries and alignment */
        CHECK(m->offset >= end);

        CHECK(m->offset <= size &&
              m->size <= size - m->offset);

        CHECK(m->offset % m->alignment == 0U);

        printf("%-16s%-8zu%zu\n",
               m->name, m->size, m->offset);

        /* Calculate internal padding */
        internal += m->offset - end;

        /* Calculate actual member storage */
        data += m->size;

        /* Calculate end of current member */
        end = m->offset + m->size;
    }

    /* Calculate trailing padding */
    size_t trailing = size - end;

    /* Verify structure layout */
    CHECK(size % alignment == 0U);

    CHECK(data + internal + trailing == size);

    printf("\nStructure Size   : %zu bytes\n", size);
    printf("Alignment        : %zu bytes\n", alignment);
    printf("Actual Data Size : %zu bytes\n", data);
    printf("Internal Padding : %zu bytes\n", internal);
    printf("Trailing Padding : %zu bytes\n", trailing);
    printf("Total Padding    : %zu bytes\n",
           internal + trailing);
}

/* Analyze original structure */
void Structure_PrintOriginalLayout(void)
{
    puts("--- Original Structure ---");

    Structure_PrintLayout(
        original, COUNT(original),
        sizeof(SensorData_t),
        _Alignof(SensorData_t));
}

/* Analyze optimized structure */
void Structure_PrintOptimizedLayout(void)
{
    puts("\n--- Optimized Structure ---");

    Structure_PrintLayout(
        optimized, COUNT(optimized),
        sizeof(SensorDataOptimized_t),
        _Alignof(SensorDataOptimized_t));
}

/* Compare structure memory consumption */
void Structure_CompareMemory(void)
{
    size_t a = sizeof(SensorData_t);
    size_t b = sizeof(SensorDataOptimized_t);

    puts("\n--- Memory Comparison ---");

    printf("Original Size    : %zu bytes\n", a);
    printf("Optimized Size   : %zu bytes\n", b);

    if (a >= b)
    {
        printf("Memory Saved     : %zu bytes\n", a - b);

        printf("Memory Reduction : %.2f%%\n",
               100.0 * (double)(a - b) / (double)a);
    }
    else
        printf("Memory Increase  : %zu bytes\n", b - a);
}

/* Calculate memory required for sensor arrays */
void Structure_PrintArrayMemory(void)
{
    size_t a = sizeof(SensorData_t[SENSOR_COUNT]);

    size_t b =
        sizeof(SensorDataOptimized_t[SENSOR_COUNT]);

    puts("\n--- Sensor Array Memory ---");

    printf("Number of Sensors : %u\n", SENSOR_COUNT);
    printf("Original Memory   : %zu bytes\n", a);
    printf("Optimized Memory  : %zu bytes\n", b);

    if (a >= b)
        printf("Total Memory Saved: %zu bytes\n", a - b);
    else
        printf("Memory Increase   : %zu bytes\n", b - a);
}

/* Main application */
int main(void)
{
    SensorData_t a = {
        .sensor_id = 1U,
        .timestamp = 123456U,
        .adc_value = 2048U,
        .status = 1U,
        .sample_count = 100U
    };

    /* Transfer identical data into optimized structure */
    SensorDataOptimized_t b = {
        .timestamp = a.timestamp,
        .sample_count = a.sample_count,
        .adc_value = a.adc_value,
        .sensor_id = a.sensor_id,
        .status = a.status
    };

    puts("--- Structure Memory Layout, Alignment and Padding ---\n");

    /* 1. Original structure layout */
    Structure_PrintOriginalLayout();

    /* 2. Optimized structure layout */
    Structure_PrintOptimizedLayout();

    /* 3. Compare memory consumption */
    Structure_CompareMemory();

    /* 4. Calculate array memory */
    Structure_PrintArrayMemory();

    /* 5. Verify data preservation */
    CHECK(a.sensor_id == b.sensor_id &&
          a.timestamp == b.timestamp &&
          a.adc_value == b.adc_value &&
          a.status == b.status &&
          a.sample_count == b.sample_count);

    puts("\nLayout and data preservation checks: PASSED");

    puts("Structure Memory Layout Status: COMPLETED");

    return EXIT_SUCCESS;
}