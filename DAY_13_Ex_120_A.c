/*! File 1: sensor.h
Contains public status codes and API declarations. */

#ifndef SENSOR_H
#define SENSOR_H

#include <stdint.h>

/* Sensor status codes */
typedef enum
{
    SENSOR_SUCCESS,
    SENSOR_INVALID_VALUE,
    SENSOR_NULL_POINTER

} SensorStatus_t;

/* Public APIs */
void Sensor_Init(void);

SensorStatus_t Sensor_Update(uint16_t value);

SensorStatus_t Sensor_GetValue(uint16_t *value);

uint32_t Sensor_GetUpdateCount(void);

#endif

/*! File 2: sensor.c
Contains private variables, private functions and public API implementations. */

#include "sensor.h"
#include <stdbool.h>
#include <stddef.h>

#define SENSOR_MAX_VALUE 4095U

/* Private module variables */
static uint16_t sensor_value = 0U;
static uint32_t update_count = 0U;

/* Private validation function */
static bool Sensor_IsValid(uint16_t value)
{
    return value <= SENSOR_MAX_VALUE;
}

/* Initialize sensor module */
void Sensor_Init(void)
{
    sensor_value = 0U;
    update_count = 0U;
}

/* Update sensor value */
SensorStatus_t Sensor_Update(uint16_t value)
{
    if (!Sensor_IsValid(value))
        return SENSOR_INVALID_VALUE;

    sensor_value = value;

    /* Prevent counter wraparound */
    if (update_count < UINT32_MAX)
        ++update_count;

    return SENSOR_SUCCESS;
}

/* Read sensor value */
SensorStatus_t Sensor_GetValue(uint16_t *value)
{
    if (value == NULL)
        return SENSOR_NULL_POINTER;

    *value = sensor_value;

    return SENSOR_SUCCESS;
}

/* Read update counter */
uint32_t Sensor_GetUpdateCount(void)
{
    return update_count;
}

/*! File 3: main.c
Contains application logic and verification tests. */
#include "sensor.h"
#include <stdio.h>
#include <inttypes.h>
#include <assert.h>

int main(void)
{
    const uint16_t samples[] = {
        1000U, 2048U, 4095U, 5000U
    };

    uint16_t value = 0U;
    SensorStatus_t result;

    puts("--- Internal Linkage Using static ---\n");

    /* 1. Initialize sensor */
    Sensor_Init();

    result = Sensor_GetValue(&value);

    assert(result == SENSOR_SUCCESS && value == 0U);
    assert(Sensor_GetUpdateCount() == 0U);

    puts("Sensor Initialized\n");

    printf("Initial Sensor Value : %u\n",
           (unsigned int)value);

    printf("Initial Update Count : %" PRIu32 "\n",
           Sensor_GetUpdateCount());

    /* 2. Process sensor samples */
    puts("\n--- Sensor Updates ---\n");

    for (size_t i = 0U;
         i < sizeof(samples) / sizeof(samples[0]); ++i)
    {
        result = Sensor_Update(samples[i]);

        printf("Input: %u | %s\n",
               (unsigned int)samples[i],
               result == SENSOR_SUCCESS ?
               "SUCCESS" : "INVALID_VALUE");

        if (i < 3U)
        {
            assert(result == SENSOR_SUCCESS);

            result = Sensor_GetValue(&value);

            assert(result == SENSOR_SUCCESS &&
                   value == samples[i]);

            assert(Sensor_GetUpdateCount()
                   == (uint32_t)(i + 1U));
        }
        else
        {
            assert(result == SENSOR_INVALID_VALUE);
        }
    }

    /* 3. Read final sensor state */
    result = Sensor_GetValue(&value);

    assert(result == SENSOR_SUCCESS && value == 4095U);
    assert(Sensor_GetUpdateCount() == 3U);

    printf("\nFinal Sensor Value : %u\n",
           (unsigned int)value);

    printf("Total Valid Updates: %" PRIu32 "\n",
           Sensor_GetUpdateCount());

    /* 4. Verification */
    puts("\n--- Verification ---\n");

    puts("Initialization Test     : PASSED");
    puts("Valid Update Test       : PASSED");
    puts("Invalid Update Test     : PASSED");

    /* NULL pointer test */
    assert(Sensor_GetValue(NULL) == SENSOR_NULL_POINTER);

    puts("NULL Pointer Test       : PASSED");

    /* State preservation test */
    result = Sensor_GetValue(&value);

    assert(result == SENSOR_SUCCESS && value == 4095U);
    assert(Sensor_GetUpdateCount() == 3U);

    puts("State Preservation Test : PASSED");

    /* Reset test */
    Sensor_Init();

    result = Sensor_GetValue(&value);

    assert(result == SENSOR_SUCCESS && value == 0U);
    assert(Sensor_GetUpdateCount() == 0U);

    puts("Reset Test              : PASSED");

    puts("\nInternal Linkage Status: COMPLETED");

    return 0;
}
