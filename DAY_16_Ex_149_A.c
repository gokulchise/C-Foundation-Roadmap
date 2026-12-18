/*
Exercise 149: Array of Structures (AoS) vs Structure of Arrays (SoA)
Difficulty: Intermediate to Advanced
Concepts: Data layout, arrays of structures, structure of arrays, memory alignment, data conversion and efficient sensor processing.


1. Objective
Develop a C program to represent multi-sensor measurements using AoS and SoA architectures, convert between both representations and compare their memory consumption and data access patterns.

*/

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <inttypes.h>
#include <stdlib.h>
#include <stdbool.h>

#define SENSOR_COUNT  4U
#define ADC_MAX_VALUE 4095U

typedef struct
{
    uint8_t sensor_id;
    uint32_t timestamp;
    uint16_t adc_value;
    uint8_t status;
} SensorData_t;

typedef struct
{
    uint8_t sensor_id[SENSOR_COUNT];
    uint32_t timestamp[SENSOR_COUNT];
    uint16_t adc_value[SENSOR_COUNT];
    uint8_t status[SENSOR_COUNT];
} SensorArray_t;

typedef enum
{
    STATUS_SUCCESS,
    STATUS_NULL_POINTER,
    STATUS_INVALID_INDEX,
    STATUS_INVALID_VALUE,
    STATUS_INVALID_ID,
    STATUS_DUPLICATE_ID
} Status_t;

/* Validate one record and check for duplicate IDs. */
static Status_t Sensor_Validate(const SensorData_t *records)
{
    for (size_t i = 0U; i < SENSOR_COUNT; ++i)
    {
        if (records[i].sensor_id == 0U)
            return STATUS_INVALID_ID;

        if (records[i].adc_value > ADC_MAX_VALUE ||
            records[i].status > 1U)
            return STATUS_INVALID_VALUE;

        for (size_t j = 0U; j < i; ++j)
            if (records[i].sensor_id == records[j].sensor_id)
                return STATUS_DUPLICATE_ID;
    }
    return STATUS_SUCCESS;
}

/* Convert AoS to SoA. */
Status_t Sensor_AoSToSoA(const SensorData_t *source,
                         SensorArray_t *destination)
{
    if (source == NULL || destination == NULL)
        return STATUS_NULL_POINTER;

    Status_t status = Sensor_Validate(source);
    if (status != STATUS_SUCCESS)
        return status;

    for (size_t i = 0U; i < SENSOR_COUNT; ++i)
    {
        destination->sensor_id[i] = source[i].sensor_id;
        destination->timestamp[i] = source[i].timestamp;
        destination->adc_value[i] = source[i].adc_value;
        destination->status[i] = source[i].status;
    }
    return STATUS_SUCCESS;
}

/* Convert SoA to AoS using temporary records. */
Status_t Sensor_SoAToAoS(const SensorArray_t *source,
                         SensorData_t *destination)
{
    if (source == NULL || destination == NULL)
        return STATUS_NULL_POINTER;

    SensorData_t temp[SENSOR_COUNT];

    for (size_t i = 0U; i < SENSOR_COUNT; ++i)
    {
        temp[i].sensor_id = source->sensor_id[i];
        temp[i].timestamp = source->timestamp[i];
        temp[i].adc_value = source->adc_value[i];
        temp[i].status = source->status[i];
    }

    Status_t status = Sensor_Validate(temp);
    if (status != STATUS_SUCCESS)
        return status;

    for (size_t i = 0U; i < SENSOR_COUNT; ++i)
        destination[i] = temp[i];

    return STATUS_SUCCESS;
}

/* Rounded ADC average from AoS. */
Status_t Sensor_AoSAverage(const SensorData_t *sensors,
                           uint16_t *average)
{
    if (sensors == NULL || average == NULL)
        return STATUS_NULL_POINTER;

    uint32_t sum = 0U;
    for (size_t i = 0U; i < SENSOR_COUNT; ++i)
    {
        if (sensors[i].adc_value > ADC_MAX_VALUE)
            return STATUS_INVALID_VALUE;
        sum += sensors[i].adc_value;
    }
    *average = (uint16_t)((sum + SENSOR_COUNT / 2U) /
                          SENSOR_COUNT);
    return STATUS_SUCCESS;
}

/* Rounded ADC average from SoA. */
Status_t Sensor_SoAAverage(const SensorArray_t *sensors,
                           uint16_t *average)
{
    if (sensors == NULL || average == NULL)
        return STATUS_NULL_POINTER;

    uint32_t sum = 0U;
    for (size_t i = 0U; i < SENSOR_COUNT; ++i)
    {
        if (sensors->adc_value[i] > ADC_MAX_VALUE)
            return STATUS_INVALID_VALUE;
        sum += sensors->adc_value[i];
    }
    *average = (uint16_t)((sum + SENSOR_COUNT / 2U) /
                          SENSOR_COUNT);
    return STATUS_SUCCESS;
}

/* Update only one ADC measurement. */
Status_t Sensor_SoAUpdateADC(SensorArray_t *sensors,
                             size_t index, uint16_t adc_value)
{
    if (sensors == NULL)
        return STATUS_NULL_POINTER;
    if (index >= SENSOR_COUNT)
        return STATUS_INVALID_INDEX;
    if (adc_value > ADC_MAX_VALUE)
        return STATUS_INVALID_VALUE;

    sensors->adc_value[index] = adc_value;
    return STATUS_SUCCESS;
}

void Sensor_PrintAoS(const SensorData_t *sensors)
{
    if (sensors == NULL)
        return;

    puts("ID   Timestamp   ADC    Status");
    for (size_t i = 0U; i < SENSOR_COUNT; ++i)
        printf("%-5u%-12" PRIu32 "%-7u%u\n",
               (unsigned)sensors[i].sensor_id,
               sensors[i].timestamp,
               (unsigned)sensors[i].adc_value,
               (unsigned)sensors[i].status);
}

void Sensor_PrintSoA(const SensorArray_t *sensors)
{
    if (sensors == NULL)
        return;

    printf("Sensor IDs :");
    for (size_t i = 0U; i < SENSOR_COUNT; ++i)
        printf(" %u", (unsigned)sensors->sensor_id[i]);

    printf("\nTimestamps :");
    for (size_t i = 0U; i < SENSOR_COUNT; ++i)
        printf(" %" PRIu32, sensors->timestamp[i]);

    printf("\nADC Values :");
    for (size_t i = 0U; i < SENSOR_COUNT; ++i)
        printf(" %u", (unsigned)sensors->adc_value[i]);

    printf("\nStatus     :");
    for (size_t i = 0U; i < SENSOR_COUNT; ++i)
        printf(" %u", (unsigned)sensors->status[i]);
    putchar('\n');
}

void Sensor_CompareMemory(void)
{
    size_t aos_size = sizeof(SensorData_t[SENSOR_COUNT]);
    size_t soa_size = sizeof(SensorArray_t);

    printf("Single AoS Record : %zu bytes\n", sizeof(SensorData_t));
    printf("Total AoS Memory  : %zu bytes\n", aos_size);
    printf("Total SoA Memory  : %zu bytes\n", soa_size);

    if (aos_size >= soa_size)
    {
        printf("Memory Saved      : %zu bytes\n", aos_size - soa_size);
        printf("Memory Reduction  : %.2f%%\n",
               100.0 * (double)(aos_size - soa_size) / (double)aos_size);
    }
    else
        printf("Memory Increase   : %zu bytes\n", soa_size - aos_size);
}

/* Always-active verification. */
#define CHECK(c) do { \
    if (!(c)) { \
        fprintf(stderr, "Test failed at line %d: %s\n", __LINE__, #c); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

/* Compare fields, not padding bytes. */
static bool Sensor_Match(const SensorData_t *a,
                         const SensorArray_t *b)
{
    for (size_t i = 0U; i < SENSOR_COUNT; ++i)
        if (a[i].sensor_id != b->sensor_id[i] ||
            a[i].timestamp != b->timestamp[i] ||
            a[i].adc_value != b->adc_value[i] ||
            a[i].status != b->status[i])
            return false;
    return true;
}

static void Sensor_Test(const SensorData_t *aos,
                        const SensorArray_t *soa)
{
    SensorData_t records[SENSOR_COUNT];
    SensorArray_t data = *soa;
    uint16_t avg = 999U;

    CHECK(Sensor_SoAToAoS(soa, records) == STATUS_SUCCESS);
    CHECK(Sensor_Match(records, soa));

    /* Invalid record in the final position. */
    records[3].sensor_id = records[0].sensor_id;
    CHECK(Sensor_AoSToSoA(records, &data) == STATUS_DUPLICATE_ID);
    records[3].sensor_id = 0U;
    CHECK(Sensor_AoSToSoA(records, &data) == STATUS_INVALID_ID);
    records[3].sensor_id = soa->sensor_id[3];
    records[3].status = 2U;
    CHECK(Sensor_AoSToSoA(records, &data) == STATUS_INVALID_VALUE);
    records[3].status = soa->status[3];
    records[3].adc_value = 5000U;
    CHECK(Sensor_AoSToSoA(records, &data) == STATUS_INVALID_VALUE);
    CHECK(Sensor_AoSAverage(records, &avg) == STATUS_INVALID_VALUE);
    CHECK(avg == 999U);
    records[3].adc_value = soa->adc_value[3];
    CHECK(Sensor_Match(records, &data));

    /* Reject invalid SoA without changing destination records. */
    data.sensor_id[3] = data.sensor_id[0];
    CHECK(Sensor_SoAToAoS(&data, records) == STATUS_DUPLICATE_ID);
    data.sensor_id[3] = 0U;
    CHECK(Sensor_SoAToAoS(&data, records) == STATUS_INVALID_ID);
    data = *soa;
    data.status[3] = 2U;
    CHECK(Sensor_SoAToAoS(&data, records) == STATUS_INVALID_VALUE);
    data = *soa;
    data.adc_value[3] = 5000U;
    CHECK(Sensor_SoAToAoS(&data, records) == STATUS_INVALID_VALUE);
    CHECK(Sensor_SoAAverage(&data, &avg) == STATUS_INVALID_VALUE);
    CHECK(avg == 999U && Sensor_Match(records, soa));

    /* Update validation and rounding. */
    data = *soa;
    CHECK(Sensor_SoAUpdateADC(&data, SIZE_MAX, 1U) == STATUS_INVALID_INDEX);
    CHECK(Sensor_SoAUpdateADC(&data, 0U, 5000U) == STATUS_INVALID_VALUE);
    CHECK(Sensor_Match(records, &data));
    CHECK(Sensor_SoAUpdateADC(&data, 0U, 4095U) == STATUS_SUCCESS);
    CHECK(data.adc_value[0] == 4095U);
    for (size_t i = 0U; i < SENSOR_COUNT; ++i)
        CHECK(Sensor_SoAUpdateADC(&data, i, 0U) == STATUS_SUCCESS);
    CHECK(Sensor_SoAAverage(&data, &avg) == STATUS_SUCCESS && avg == 0U);
    CHECK(Sensor_SoAUpdateADC(&data, 0U, 2U) == STATUS_SUCCESS);
    CHECK(Sensor_SoAAverage(&data, &avg) == STATUS_SUCCESS && avg == 1U);
    CHECK(Sensor_SoAToAoS(&data, records) == STATUS_SUCCESS);
    CHECK(Sensor_AoSAverage(records, &avg) == STATUS_SUCCESS && avg == 1U);

    /* NULL pointer checks. */
    CHECK(Sensor_AoSToSoA(NULL, &data) == STATUS_NULL_POINTER);
    CHECK(Sensor_AoSToSoA(aos, NULL) == STATUS_NULL_POINTER);
    CHECK(Sensor_SoAToAoS(NULL, records) == STATUS_NULL_POINTER);
    CHECK(Sensor_SoAToAoS(soa, NULL) == STATUS_NULL_POINTER);
    CHECK(Sensor_AoSAverage(NULL, &avg) == STATUS_NULL_POINTER);
    CHECK(Sensor_AoSAverage(aos, NULL) == STATUS_NULL_POINTER);
    CHECK(Sensor_SoAAverage(NULL, &avg) == STATUS_NULL_POINTER);
    CHECK(Sensor_SoAAverage(soa, NULL) == STATUS_NULL_POINTER);
    CHECK(Sensor_SoAUpdateADC(NULL, 0U, 0U) == STATUS_NULL_POINTER);
    Sensor_PrintAoS(NULL);
    Sensor_PrintSoA(NULL);
    CHECK(avg == 1U);
}

int main(void)
{
    const SensorData_t aos[SENSOR_COUNT] = {
        {1U, 1000U, 1200U, 0U},
        {2U, 1100U, 2400U, 1U},
        {3U, 1200U, 3600U, 1U},
        {4U, 1300U, 800U,  0U}
    };
    SensorArray_t soa = {0};
    SensorData_t reconstructed[SENSOR_COUNT];
    uint16_t aos_avg = 0U, soa_avg = 0U;

    puts("--- Original AoS ---");
    Sensor_PrintAoS(aos);

    CHECK(Sensor_AoSToSoA(aos, &soa) == STATUS_SUCCESS);
    CHECK(Sensor_Match(aos, &soa));
    puts("\n--- Converted SoA ---");
    Sensor_PrintSoA(&soa);

    CHECK(Sensor_AoSAverage(aos, &aos_avg) == STATUS_SUCCESS);
    CHECK(Sensor_SoAAverage(&soa, &soa_avg) == STATUS_SUCCESS);
    CHECK(aos_avg == 2000U && soa_avg == 2000U);
    printf("\nAoS Average: %u\n", (unsigned)aos_avg);
    printf("SoA Average: %u\n", (unsigned)soa_avg);

    puts("\n--- SoA Measurement Update ---");
    printf("Previous ADC: %u\n", (unsigned)soa.adc_value[2]);
    CHECK(Sensor_SoAUpdateADC(&soa, 2U, 4000U) == STATUS_SUCCESS);
    CHECK(Sensor_SoAAverage(&soa, &soa_avg) == STATUS_SUCCESS);
    CHECK(soa_avg == 2100U);
    printf("Updated ADC : %u\n", (unsigned)soa.adc_value[2]);
    printf("New Average : %u\n", (unsigned)soa_avg);

    CHECK(Sensor_SoAToAoS(&soa, reconstructed) == STATUS_SUCCESS);
    CHECK(Sensor_Match(reconstructed, &soa));
    for (size_t i = 0U; i < SENSOR_COUNT; ++i)
    {
        CHECK(reconstructed[i].sensor_id == aos[i].sensor_id);
        CHECK(reconstructed[i].timestamp == aos[i].timestamp);
        CHECK(reconstructed[i].status == aos[i].status);
        CHECK(reconstructed[i].adc_value == (i == 2U ? 4000U : aos[i].adc_value));
    }
    puts("\n--- Reconstructed AoS ---");
    Sensor_PrintAoS(reconstructed);

    puts("\n--- Memory Comparison ---");
    Sensor_CompareMemory();

    Sensor_Test(aos, &soa);
    puts("\nAll API checks: PASSED");
    puts("AoS and SoA Status: COMPLETED");
    return EXIT_SUCCESS;
}
