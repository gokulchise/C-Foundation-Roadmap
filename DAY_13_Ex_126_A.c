/*! File 1: config.h
Shared configuration declarations. */

#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>

#define LOGGER_CAPACITY 5U

/* External configuration declarations */
extern const uint16_t temperature_limit;
extern const uint16_t humidity_limit;

#endif


/*! File 2: config.c
Actual configuration definitions. */

#include "config.h"

/* Fixed-point representation: value x 100 */
const uint16_t temperature_limit = 4000U;
const uint16_t humidity_limit = 8000U;


/*! File 3: logger.h
Public data types, status codes and API declarations. */

#ifndef LOGGER_H
#define LOGGER_H

#include <stdint.h>
#include <stddef.h>

/* Memory-optimized sensor record */
typedef struct
{
    uint32_t timestamp;
    uint16_t temperature;
    uint16_t humidity;
    uint8_t sensor_id;
    uint8_t status;

} SensorRecord_t;

/* Logger operation status */
typedef enum
{
    LOGGER_SUCCESS,
    LOGGER_FULL,
    LOGGER_EMPTY,
    LOGGER_INVALID_INDEX,
    LOGGER_INVALID_VALUE,
    LOGGER_NULL_POINTER

} LoggerStatus_t;

/* Public APIs */
void Logger_Init(void);

LoggerStatus_t Logger_Add(
    const SensorRecord_t *record);

LoggerStatus_t Logger_Get(
    size_t index, SensorRecord_t *record);

LoggerStatus_t Logger_GetLatest(
    SensorRecord_t *record);

size_t Logger_GetCount(void);

size_t Logger_GetCapacity(void);

size_t Logger_GetMemoryUsage(void);

void Logger_Clear(void);

#endif


/*! File 4: logger.c
Private static storage and complete logger implementation. */

#include "logger.h"
#include "config.h"
#include <stdbool.h>

/* Private module storage */
static SensorRecord_t records[LOGGER_CAPACITY];

static size_t record_count = 0U;

/* Validate sensor record */
static bool Logger_IsValid(const SensorRecord_t *record)
{
    return record->temperature <= 10000U &&
           record->humidity <= 10000U &&
           record->sensor_id >= 1U &&
           record->sensor_id <= 4U;
}

/* Calculate sensor alarm status */
static uint8_t Logger_EvaluateStatus(
    const SensorRecord_t *record)
{
    uint8_t status = 0U;

    if (record->temperature >= temperature_limit)
        status |= 1U;

    if (record->humidity >= humidity_limit)
        status |= 2U;

    return status;
}

/* Initialize logger */
void Logger_Init(void)
{
    Logger_Clear();
}

/* Add new sensor record */
LoggerStatus_t Logger_Add(const SensorRecord_t *record)
{
    if (record == NULL)
        return LOGGER_NULL_POINTER;

    if (!Logger_IsValid(record))
        return LOGGER_INVALID_VALUE;

    if (record_count >= LOGGER_CAPACITY)
        return LOGGER_FULL;

    /* Copy into private storage */
    records[record_count] = *record;

    /* Calculate status internally */
    records[record_count].status =
        Logger_EvaluateStatus(record);

    ++record_count;

    return LOGGER_SUCCESS;
}

/* Retrieve record by index */
LoggerStatus_t Logger_Get(size_t index,
                           SensorRecord_t *record)
{
    if (record == NULL)
        return LOGGER_NULL_POINTER;

    if (record_count == 0U)
        return LOGGER_EMPTY;

    if (index >= record_count)
        return LOGGER_INVALID_INDEX;

    /* Copy into caller-owned memory */
    *record = records[index];

    return LOGGER_SUCCESS;
}

/* Retrieve latest sensor record */
LoggerStatus_t Logger_GetLatest(SensorRecord_t *record)
{
    if (record == NULL)
        return LOGGER_NULL_POINTER;

    if (record_count == 0U)
        return LOGGER_EMPTY;

    return Logger_Get(record_count - 1U, record);
}

/* Get number of stored records */
size_t Logger_GetCount(void)
{
    return record_count;
}

/* Get maximum logger capacity */
size_t Logger_GetCapacity(void)
{
    return LOGGER_CAPACITY;
}

/* Get record buffer memory consumption */
size_t Logger_GetMemoryUsage(void)
{
    return sizeof(records);
}

/* Logically clear all records */
void Logger_Clear(void)
{
    record_count = 0U;
}


/*! File 5: main.c
Application logic, memory analysis and verification.*/

#include "logger.h"
#include "config.h"
#include <stdio.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdlib.h>

/* Unoptimized structure for comparison */
typedef struct
{
    uint8_t sensor_id;
    uint32_t timestamp;
    uint8_t status;
    uint16_t temperature;
    uint16_t humidity;

} SensorRecordOriginal_t;

/* Test checks remain active with NDEBUG */
#define CHECK(condition) do { \
    if (!(condition)) { \
        fprintf(stderr, "FAIL at line %d: %s\n", \
                __LINE__, #condition); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

/* Convert sensor status to readable text */
static const char *Status_Name(uint8_t status)
{
    switch (status)
    {
        case 0U: return "NORMAL";
        case 1U: return "HIGH_TEMPERATURE";
        case 2U: return "HIGH_HUMIDITY";
        case 3U: return "BOTH_HIGH";
        default: return "UNKNOWN";
    }
}

/* Compare individual record members */
static bool Record_Equals(const SensorRecord_t *a,
                          const SensorRecord_t *b)
{
    return a->timestamp == b->timestamp &&
           a->temperature == b->temperature &&
           a->humidity == b->humidity &&
           a->sensor_id == b->sensor_id &&
           a->status == b->status;
}

/* Display fixed-point sensor values */
static void Record_Print(const SensorRecord_t *r)
{
    printf("%-6" PRIu32 " %-4u %3u.%02u   %3u.%02u    %s\n",
           r->timestamp,
           (unsigned)r->sensor_id,
           (unsigned)(r->temperature / 100U),
           (unsigned)(r->temperature % 100U),
           (unsigned)(r->humidity / 100U),
           (unsigned)(r->humidity % 100U),
           Status_Name(r->status));
}

int main(void)
{
    /* Simulated sensor measurements */
    const SensorRecord_t samples[] = {
        {1000U, 2550U, 6000U, 1U, 99U},
        {2000U, 2700U, 6500U, 2U, 99U},
        {3000U, 4200U, 7000U, 1U, 99U},
        {4000U, 2850U, 8500U, 2U, 99U},
        {5000U, 2600U, 6200U, 1U, 99U},
        {6000U, 2900U, 6400U, 2U, 99U}
    };

    const uint8_t expected[] = {
        0U, 0U, 1U, 2U, 0U
    };

    SensorRecord_t out = {0};
    SensorRecord_t saved;
    SensorRecord_t test;

    puts("--- Memory-Efficient Sensor Data Logger ---\n");

    /* 1. Initialize logger */
    Logger_Init();

    CHECK(Logger_GetCount() == 0U);

    puts("Logger Initialized\n");

    printf("Capacity          : %zu records\n",
           Logger_GetCapacity());

    printf("Record Size       : %zu bytes\n",
           sizeof(SensorRecord_t));

    printf("Record Buffer     : %zu bytes\n",
           Logger_GetMemoryUsage());

    /* Verify empty logger */
    CHECK(Logger_Get(0U, &out) == LOGGER_EMPTY);

    CHECK(Logger_GetLatest(&out) == LOGGER_EMPTY);

    test = (SensorRecord_t){0};

    CHECK(Record_Equals(&out, &test));

    /* 2. Add sensor records */
    puts("\n--- Adding Sensor Records ---\n");

    for (size_t i = 0U;
         i < sizeof(samples) / sizeof(samples[0]); ++i)
    {
        LoggerStatus_t status = Logger_Add(&samples[i]);

        CHECK(status == (i < LOGGER_CAPACITY ?
                         LOGGER_SUCCESS : LOGGER_FULL));

        printf("Record %zu : %s\n",
               i + 1U,
               status == LOGGER_SUCCESS ?
               "SUCCESS" : "LOGGER_FULL");
    }

    CHECK(Logger_GetCount() == LOGGER_CAPACITY);

    /* 3. Retrieve and display records */
    puts("\n--- Stored Sensor Records ---\n");

    puts("Time   ID   Temp     Humidity  Status");

    for (size_t i = 0U; i < Logger_GetCount(); ++i)
    {
        CHECK(Logger_Get(i, &out) == LOGGER_SUCCESS);

        test = samples[i];
        test.status = expected[i];

        CHECK(Record_Equals(&out, &test));

        Record_Print(&out);
    }

    /* Verify latest record */
    CHECK(Logger_GetLatest(&out) == LOGGER_SUCCESS);

    test = samples[4];
    test.status = expected[4];

    CHECK(Record_Equals(&out, &test));

    saved = out;

    /* Invalid index tests */
    CHECK(Logger_Get(5U, &out) == LOGGER_INVALID_INDEX);

    CHECK(Logger_Get(SIZE_MAX, &out) ==
          LOGGER_INVALID_INDEX);

    CHECK(Record_Equals(&out, &saved));

    /* NULL pointer tests */
    CHECK(Logger_Add(NULL) == LOGGER_NULL_POINTER);

    CHECK(Logger_Get(0U, NULL) == LOGGER_NULL_POINTER);

    CHECK(Logger_GetLatest(NULL) == LOGGER_NULL_POINTER);

    /* Verify existing records are preserved */
    CHECK(Logger_GetCount() == LOGGER_CAPACITY);

    for (size_t i = 0U; i < Logger_GetCount(); ++i)
    {
        CHECK(Logger_Get(i, &out) == LOGGER_SUCCESS);

        test = samples[i];
        test.status = expected[i];

        CHECK(Record_Equals(&out, &test));
    }

    /* 4. Memory analysis */
    puts("\n--- Memory Analysis ---\n");

    size_t original =
        LOGGER_CAPACITY * sizeof(SensorRecordOriginal_t);

    size_t optimized = Logger_GetMemoryUsage();

    CHECK(optimized ==
          LOGGER_CAPACITY * sizeof(SensorRecord_t));

    printf("Original Record Size : %zu bytes\n",
           sizeof(SensorRecordOriginal_t));

    printf("Optimized Record Size: %zu bytes\n",
           sizeof(SensorRecord_t));

    printf("Original Buffer Size : %zu bytes\n", original);

    printf("Optimized Buffer Size: %zu bytes\n", optimized);

    if (original >= optimized)
    {
        printf("Memory Saved         : %zu bytes\n",
               original - optimized);

        printf("Memory Reduction     : %.2f%%\n",
               100.0 * (double)(original - optimized) /
               (double)original);
    }
    else
    {
        printf("Additional Memory    : %zu bytes\n",
               optimized - original);
    }

    /* 5. Empty and clear logger tests */
    Logger_Clear();

    CHECK(Logger_GetCount() == 0U);

    CHECK(Logger_GetLatest(&out) == LOGGER_EMPTY);

    CHECK(Record_Equals(&out, &saved));

    /* Invalid humidity test */
    test = samples[0];
    test.humidity = 11000U;

    CHECK(Logger_Add(&test) == LOGGER_INVALID_VALUE);

    /* Invalid temperature test */
    test = samples[0];
    test.temperature = 10001U;

    CHECK(Logger_Add(&test) == LOGGER_INVALID_VALUE);

    /* Invalid sensor ID tests */
    test = samples[0];
    test.sensor_id = 0U;

    CHECK(Logger_Add(&test) == LOGGER_INVALID_VALUE);

    test.sensor_id = 5U;

    CHECK(Logger_Add(&test) == LOGGER_INVALID_VALUE);

    CHECK(Logger_GetCount() == 0U);

    /* Combined high-temperature and humidity test */
    test = (SensorRecord_t){
        7000U, 4500U, 9000U, 4U, 99U
    };

    CHECK(Logger_Add(&test) == LOGGER_SUCCESS);

    CHECK(Logger_GetLatest(&out) == LOGGER_SUCCESS);

    CHECK(out.status == 3U);

    /* Exact threshold boundary test */
    test = (SensorRecord_t){
        8000U, 4000U, 8000U, 1U, 99U
    };

    CHECK(Logger_Add(&test) == LOGGER_SUCCESS);

    CHECK(Logger_GetLatest(&out) == LOGGER_SUCCESS);

    CHECK(out.status == 3U);

    /* Minimum sensor value test */
    test = (SensorRecord_t){
        9000U, 0U, 0U, 1U, 99U
    };

    CHECK(Logger_Add(&test) == LOGGER_SUCCESS);

    CHECK(Logger_GetLatest(&out) == LOGGER_SUCCESS);

    CHECK(out.status == 0U);

    /* Maximum sensor value test */
    test = (SensorRecord_t){
        10000U, 10000U, 10000U, 4U, 99U
    };

    CHECK(Logger_Add(&test) == LOGGER_SUCCESS);

    CHECK(Logger_GetLatest(&out) == LOGGER_SUCCESS);

    CHECK(out.status == 3U);

    /* Verify caller-owned copy independence */
    out.temperature = 0U;

    CHECK(Logger_GetLatest(&out) == LOGGER_SUCCESS);

    CHECK(out.temperature == 10000U);

    /* Final clear test */
    Logger_Clear();

    CHECK(Logger_GetCount() == 0U);

    CHECK(Logger_GetLatest(&out) == LOGGER_EMPTY);

    /* 6. Verification summary */
    puts("\n--- Verification ---\n");

    puts("Initialization Test     : PASSED");
    puts("Record Storage Test     : PASSED");
    puts("Record Retrieval Test   : PASSED");
    puts("Latest Record Test      : PASSED");
    puts("Full Buffer Test        : PASSED");
    puts("Empty Buffer Test       : PASSED");
    puts("Invalid Value Test      : PASSED");
    puts("Invalid Index Test      : PASSED");
    puts("NULL Pointer Test       : PASSED");
    puts("Combined Status Test    : PASSED");
    puts("State Preservation Test : PASSED");
    puts("Memory Calculation Test : PASSED");
    puts("Clear Logger Test       : PASSED");

    puts("\nCapstone Status: COMPLETED");

    return EXIT_SUCCESS;
}