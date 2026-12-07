#include <stdio.h>
#include <stdint.h>
#include <assert.h>

/* Sensor status codes */
typedef enum
{
    SENSOR_SUCCESS,
    SENSOR_COMM_ERROR,
    SENSOR_INVALID_PARAM
} SensorStatus_t;

/* Mock sensor data */
typedef struct
{
    int16_t temperature;
    SensorStatus_t status;

} MockSensor_t;

/* Generic sensor driver interface */
typedef struct
{
    void *context;

    SensorStatus_t (*read)(void *context,
                           int16_t *temperature);

} SensorDriver_t;

/* Simulated sensor read function */
SensorStatus_t Sensor_MockRead(
    void *context,
    int16_t *temperature)
{
    if ((context == NULL) || (temperature == NULL))
    {
        return SENSOR_INVALID_PARAM;
    }

    MockSensor_t *sensor = (MockSensor_t *)context;

    /* Update temperature only on success */
    if (sensor->status == SENSOR_SUCCESS)
    {
        *temperature = sensor->temperature;
    }

    return sensor->status;
}

/* Generic sensor read API */
SensorStatus_t Sensor_Read(
    const SensorDriver_t *driver,
    int16_t *temperature)
{
    int16_t temporary = 0;
    SensorStatus_t status;

    /* Validate parameters */
    if ((driver == NULL) ||
        (driver->context == NULL) ||
        (driver->read == NULL) ||
        (temperature == NULL))
    {
        return SENSOR_INVALID_PARAM;
    }

    /* Execute sensor-specific callback */
    status = driver->read(driver->context, &temporary);

    /* Update output only on success */
    if (status == SENSOR_SUCCESS)
    {
        *temperature = temporary;
    }

    return status;
}

/* Main function */
int main(void)
{
    MockSensor_t mock_sensor = {
        .temperature = 25,
        .status = SENSOR_SUCCESS
    };

    SensorDriver_t sensor_driver = {
        .context = &mock_sensor,
        .read = Sensor_MockRead
    };

    int16_t temperature = 0;
    SensorStatus_t status;
    uint8_t passed_count = 0U;

    /* Test 1: Normal temperature */
    status = Sensor_Read(&sensor_driver, &temperature);

    assert(status == SENSOR_SUCCESS);
    assert(temperature == 25);

    passed_count++;
    printf("Test 1: Normal Temperature   - PASSED\n");

    /* Test 2: High temperature */
    mock_sensor.temperature = 85;

    status = Sensor_Read(&sensor_driver, &temperature);

    assert(status == SENSOR_SUCCESS);
    assert(temperature == 85);

    passed_count++;
    printf("Test 2: High Temperature     - PASSED\n");

    /* Test 3: Negative temperature */
    mock_sensor.temperature = -10;

    status = Sensor_Read(&sensor_driver, &temperature);

    assert(status == SENSOR_SUCCESS);
    assert(temperature == -10);

    passed_count++;
    printf("Test 3: Negative Temperature - PASSED\n");

    /* Test 4: Communication error */
    mock_sensor.status = SENSOR_COMM_ERROR;
    mock_sensor.temperature = 50;

    status = Sensor_Read(&sensor_driver, &temperature);

    assert(status == SENSOR_COMM_ERROR);
    assert(temperature == -10);

    passed_count++;
    printf("Test 4: Communication Error  - PASSED\n");

    mock_sensor.status = SENSOR_SUCCESS;

    /* Test 5: NULL driver */
    status = Sensor_Read(NULL, &temperature);

    assert(status == SENSOR_INVALID_PARAM);

    passed_count++;
    printf("Test 5: NULL Driver          - PASSED\n");

    /* Test 6: NULL context */
    sensor_driver.context = NULL;

    status = Sensor_Read(&sensor_driver, &temperature);

    assert(status == SENSOR_INVALID_PARAM);

    passed_count++;
    printf("Test 6: NULL Context         - PASSED\n");

    sensor_driver.context = &mock_sensor;

    /* Test 7: NULL callback */
    sensor_driver.read = NULL;

    status = Sensor_Read(&sensor_driver, &temperature);

    assert(status == SENSOR_INVALID_PARAM);

    passed_count++;
    printf("Test 7: NULL Callback        - PASSED\n");

    sensor_driver.read = Sensor_MockRead;

    /* Test 8: NULL output pointer */
    status = Sensor_Read(&sensor_driver, NULL);

    assert(status == SENSOR_INVALID_PARAM);

    passed_count++;
    printf("Test 8: NULL Output Pointer  - PASSED\n");

    /* Display test summary */
    printf("\nTotal Tests  : 8\n");

    printf("Passed Tests : %u\n",
           (unsigned int)passed_count);

    printf("\nAll Tests Passed.\n");

    return 0;
}