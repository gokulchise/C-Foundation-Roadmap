
/*! File 1: common.h
Contains shared data types, status codes and configuration constants. */

#ifndef EX132_COMMON_H
#define EX132_COMMON_H

#include <stdint.h>

/* Sensor configuration */
#define TEMPERATURE_MAX   10000U
#define HUMIDITY_MAX      10000U

#define TEMPERATURE_LIMIT 4000U
#define HUMIDITY_LIMIT    8000U

/* Common status codes */
typedef enum
{
    STATUS_SUCCESS,
    STATUS_INVALID_VALUE,
    STATUS_NULL_POINTER

} Status_t;

/* Common sensor data structure */
typedef struct
{
    uint16_t temperature;
    uint16_t humidity;

} SensorData_t;

#endif


/*! File 2: sensor.h
Contains public sensor API declarations. */

#ifndef EX132_SENSOR_H
#define EX132_SENSOR_H

#include "common.h"

/* Validate sensor data */
Status_t Sensor_Validate(const SensorData_t *data);

/* Copy sensor data */
Status_t Sensor_Copy(const SensorData_t *source,
                     SensorData_t *destination);

#endif


/*! File 3: sensor.c
Contains sensor validation and copying operations. */

#include "sensor.h"
#include <stddef.h>

/* Validate sensor measurement */
Status_t Sensor_Validate(const SensorData_t *data)
{
    if (data == NULL)
        return STATUS_NULL_POINTER;

    if (data->temperature > TEMPERATURE_MAX ||
        data->humidity > HUMIDITY_MAX)
    {
        return STATUS_INVALID_VALUE;
    }

    return STATUS_SUCCESS;
}

/* Safely copy sensor data */
Status_t Sensor_Copy(const SensorData_t *source,
                     SensorData_t *destination)
{
    if (destination == NULL)
        return STATUS_NULL_POINTER;

    Status_t result = Sensor_Validate(source);

    if (result != STATUS_SUCCESS)
        return result;

    *destination = *source;

    return STATUS_SUCCESS;
}


/*! File 4: monitor.h
Contains public monitoring API declarations. */

#ifndef EX132_MONITOR_H
#define EX132_MONITOR_H

#include "common.h"

/* Evaluate sensor status */
Status_t Monitor_Evaluate(const SensorData_t *data,
                          uint8_t *status);

/* Display sensor information */
void Monitor_Display(const SensorData_t *data,
                     uint8_t status);

#endif


/*! File 5: monitor.c
Contains sensor status evaluation and display operations. */

#include "monitor.h"
#include "sensor.h"
#include <stdio.h>

/* Evaluate sensor alarm status */
Status_t Monitor_Evaluate(const SensorData_t *data,
                          uint8_t *status)
{
    if (status == NULL)
        return STATUS_NULL_POINTER;

    Status_t result = Sensor_Validate(data);

    if (result != STATUS_SUCCESS)
        return result;

    uint8_t flags = 0U;

    /* Temperature alarm */
    if (data->temperature >= TEMPERATURE_LIMIT)
        flags |= 1U;

    /* Humidity alarm */
    if (data->humidity >= HUMIDITY_LIMIT)
        flags |= 2U;

    *status = flags;

    return STATUS_SUCCESS;
}

/* Display sensor information */
void Monitor_Display(const SensorData_t *data,
                     uint8_t status)
{
    static const char *const names[] = {
        "NORMAL",
        "HIGH_TEMPERATURE",
        "HIGH_HUMIDITY",
        "BOTH_HIGH"
    };

    if (data == NULL)
        return;

    printf("%3u.%02u C    %3u.%02u %%   %s\n",
           (unsigned)(data->temperature / 100U),
           (unsigned)(data->temperature % 100U),
           (unsigned)(data->humidity / 100U),
           (unsigned)(data->humidity % 100U),
           Sensor_Validate(data) != STATUS_SUCCESS ?
           "INVALID_VALUE" :
           (status <= 3U ? names[status] : "UNKNOWN"));
}


/*! File 6: main.c
Contains application logic, deliberate multiple header inclusion and verification tests. */

#include "common.h"
#include "sensor.h"
#include "monitor.h"

/* Deliberate repeated inclusion */
#include "common.h"
#include "sensor.h"
#include "monitor.h"

#include <stdio.h>
#include <assert.h>

int main(void)
{
    const SensorData_t samples[] = {
        {2550U, 6000U},
        {4200U, 6500U},
        {2800U, 8500U},
        {4500U, 9000U},
        {2500U, 11000U}
    };

    const uint8_t expected[] = {
        0U, 1U, 2U, 3U
    };

    SensorData_t copy = {0U, 0U};

    uint8_t status = 0U;

    puts("--- Header Guards and Reusable Module Headers ---\n");

    /* 1. Sensor monitoring */
    puts("--- Sensor Monitoring ---\n");

    puts("Temperature  Humidity   Status");
    puts("-----------------------------------------");

    for (size_t i = 0U;
         i < sizeof(samples) / sizeof(samples[0]); ++i)
    {
        status = 99U;

        Status_t result =
            Monitor_Evaluate(&samples[i], &status);

        if (i < sizeof(expected) / sizeof(expected[0]))
        {
            assert(result == STATUS_SUCCESS);

            assert(status == expected[i]);
        }
        else
        {
            assert(result == STATUS_INVALID_VALUE);

            assert(status == 99U);
        }

        Monitor_Display(&samples[i], status);
    }

    /* 2. Verification */
    puts("\n--- Verification ---\n");

    puts("Multiple Inclusion Test  : PASSED");

    /* Sensor validation tests */
    const SensorData_t invalid_temp = {10001U, 6000U};
    const SensorData_t zero = {0U, 0U};
    const SensorData_t maximum = {10000U, 10000U};

    assert(Sensor_Validate(&samples[0])
           == STATUS_SUCCESS);

    assert(Sensor_Validate(&samples[4])
           == STATUS_INVALID_VALUE);

    assert(Sensor_Validate(&invalid_temp)
           == STATUS_INVALID_VALUE);

    assert(Sensor_Validate(&zero)
           == STATUS_SUCCESS);

    assert(Sensor_Validate(&maximum)
           == STATUS_SUCCESS);

    puts("Sensor Validation Test   : PASSED");

    /* Sensor copy test */
    assert(Sensor_Copy(&samples[0], &copy)
           == STATUS_SUCCESS);

    assert(copy.temperature == 2550U &&
           copy.humidity == 6000U);

    puts("Sensor Copy Test         : PASSED");

    puts("Monitor Evaluation Test : PASSED");

    /* Threshold boundary tests */
    const SensorData_t below = {3999U, 7999U};
    const SensorData_t boundary = {4000U, 8000U};

    assert(Monitor_Evaluate(&below, &status)
           == STATUS_SUCCESS);

    assert(status == 0U);

    assert(Monitor_Evaluate(&boundary, &status)
           == STATUS_SUCCESS);

    assert(status == 3U);

    puts("Threshold Boundary Test  : PASSED");

    /* NULL pointer tests */
    assert(Sensor_Validate(NULL)
           == STATUS_NULL_POINTER);

    assert(Sensor_Copy(NULL, &copy)
           == STATUS_NULL_POINTER);

    assert(Sensor_Copy(&samples[0], NULL)
           == STATUS_NULL_POINTER);

    assert(Monitor_Evaluate(NULL, &status)
           == STATUS_NULL_POINTER);

    assert(Monitor_Evaluate(&samples[0], NULL)
           == STATUS_NULL_POINTER);

    puts("NULL Pointer Test        : PASSED");

    /* Output preservation tests */
    assert(Sensor_Copy(&samples[4], &copy)
           == STATUS_INVALID_VALUE);

    assert(copy.temperature == 2550U &&
           copy.humidity == 6000U);

    assert(Monitor_Evaluate(&samples[4], &status)
           == STATUS_INVALID_VALUE);

    assert(status == 3U);

    puts("Output Preservation Test : PASSED");

    puts("\nHeader Guard Status: COMPLETED");

    return 0;
}

