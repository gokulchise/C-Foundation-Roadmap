#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

#define SENSOR_COUNT        3

#define TEMP_MIN_LIMIT      20.0f
#define TEMP_MAX_LIMIT      40.0f

// --------------------------------------------
// 1. ENUMS AND STRUCTURES
// --------------------------------------------

// Driver return codes
typedef enum {
    DRIVER_OK = 0,
    DRIVER_ERROR,
    DRIVER_INVALID_PARAM,
    DRIVER_NOT_INITIALIZED
} eDriverResult;

// Temperature status
typedef enum {
    TEMP_LOW = 0,
    TEMP_NORMAL,
    TEMP_HIGH
} eTemperatureStatus;

// Calibration
typedef struct {
    float gain;
    float offset;
} stCalibration;

// Hardware read callback
typedef eDriverResult (*TemperatureReadCallback)(
    void *context,
    float *rawTemperature
);

// Driver configuration
typedef struct {
    uint8_t sensorID;
    stCalibration calibration;
    TemperatureReadCallback readCallback;
    void *context;
} stTemperatureConfig;

// Driver object
typedef struct {
    stTemperatureConfig config;
    float rawTemperature;
    float calibratedTemperature;
    eTemperatureStatus status;
    uint8_t initialized;
} stTemperatureDriver;

// Simulated hardware sensor
typedef struct {
    float simulatedTemperature;
} SimulatedSensor;

// --------------------------------------------
// 2. FUNCTION DECLARATIONS
// --------------------------------------------

eDriverResult Temperature_Init(
    stTemperatureDriver *driver,
    const stTemperatureConfig *config
);

eDriverResult Temperature_Process(
    stTemperatureDriver *driver
);

static inline eTemperatureStatus Temperature_GetStatus(
    float temperature
);

eDriverResult SimulatedSensor_Read(
    void *context,
    float *rawTemperature
);

eDriverResult SimulatedSensor_Fail(
    void *context,
    float *rawTemperature
);

const char *Temperature_StatusText(
    eTemperatureStatus status
);

// --------------------------------------------
// 3. MAIN APPLICATION
// --------------------------------------------

int main(void)
{
    SimulatedSensor sSource[SENSOR_COUNT] = {
        {30.0f},
        {35.0f},
        {42.0f}
    };

    stTemperatureConfig sConfig[SENSOR_COUNT] = {
        {1, {1.05f,  1.50f}, SimulatedSensor_Read, &sSource[0]},
        {2, {0.95f, -2.00f}, SimulatedSensor_Read, &sSource[1]},
        {3, {1.10f,  0.50f}, SimulatedSensor_Read, &sSource[2]}
    };

    stTemperatureDriver sDriver[SENSOR_COUNT] = {0};

    eDriverResult result;

    uint8_t lowCount = 0;
    uint8_t normalCount = 0;
    uint8_t highCount = 0;

    printf("------ TEMPERATURE DRIVER SYSTEM ------\n\n");

    // Step 1: Initialize all drivers
    for (int i = 0; i < SENSOR_COUNT; i++) {

        result = Temperature_Init(
            &sDriver[i],
            &sConfig[i]
        );

        if (result != DRIVER_OK) {
            printf("Sensor %u initialization failed: %d\n",
                   (unsigned)sConfig[i].sensorID,
                   (int)result);
            return 1;
        }
    }

    // Step 2: Process all sensors
    for (int i = 0; i < SENSOR_COUNT; i++) {

        result = Temperature_Process(&sDriver[i]);

        if (result != DRIVER_OK) {
            printf("Sensor %u processing failed: %d\n",
                   (unsigned)sDriver[i].config.sensorID,
                   (int)result);
            continue;
        }

        printf("Sensor ID               : %u\n",
               (unsigned)sDriver[i].config.sensorID);

        printf("Raw Temperature         : %.2f C\n",
               sDriver[i].rawTemperature);

        printf("Calibrated Temperature  : %.2f C\n",
               sDriver[i].calibratedTemperature);

        printf("Status                  : %s\n",
               Temperature_StatusText(sDriver[i].status));

        printf("Driver Result           : OK\n\n");

        // Step 3: Update summary counts
        switch (sDriver[i].status) {

            case TEMP_LOW:
                lowCount++;
                break;

            case TEMP_NORMAL:
                normalCount++;
                break;

            case TEMP_HIGH:
                highCount++;
                break;

            default:
                break;
        }
    }

    // Step 4: Display summary
    printf("------ SENSOR SUMMARY ------\n");
    printf("Total Sensors           : %d\n", SENSOR_COUNT);
    printf("LOW                     : %u\n", (unsigned)lowCount);
    printf("NORMAL                  : %u\n", (unsigned)normalCount);
    printf("HIGH                    : %u\n", (unsigned)highCount);

    // ----------------------------------------
    // 4. DRIVER VALIDATION TESTS
    // ----------------------------------------

    printf("\n------ DRIVER VALIDATION TESTS ------\n");

    // Test 1: NULL driver
    result = Temperature_Process(NULL);

    printf("NULL driver test        : %s\n",
           result == DRIVER_INVALID_PARAM ? "PASS" : "FAIL");

    // Test 2: Uninitialized driver
    stTemperatureDriver uninitializedDriver = {0};

    result = Temperature_Process(&uninitializedDriver);

    printf("Uninitialized test      : %s\n",
           result == DRIVER_NOT_INITIALIZED ? "PASS" : "FAIL");

    // Test 3: Invalid callback configuration
    stTemperatureConfig invalidConfig = sConfig[0];
    invalidConfig.readCallback = NULL;

    stTemperatureDriver invalidDriver = {0};

    result = Temperature_Init(&invalidDriver, &invalidConfig);

    printf("Invalid callback test   : %s\n",
           result == DRIVER_INVALID_PARAM ? "PASS" : "FAIL");

    // Test 4: Callback failure preserves last valid data
    float previousRaw = sDriver[0].rawTemperature;
    float previousCalibrated = sDriver[0].calibratedTemperature;
    eTemperatureStatus previousStatus = sDriver[0].status;

    // Temporarily replace the callback with a failing one
    TemperatureReadCallback previousCallback =
        sDriver[0].config.readCallback;

    sDriver[0].config.readCallback = SimulatedSensor_Fail;

    result = Temperature_Process(&sDriver[0]);

    int failureTestPassed =
        (result == DRIVER_ERROR) &&
        (sDriver[0].rawTemperature == previousRaw) &&
        (sDriver[0].calibratedTemperature == previousCalibrated) &&
        (sDriver[0].status == previousStatus);

    printf("Callback failure test   : %s\n",
           failureTestPassed ? "PASS" : "FAIL");

    // Restore the original callback
    sDriver[0].config.readCallback = previousCallback;

    return 0;
}

// --------------------------------------------
// 5. DRIVER INITIALIZATION
// --------------------------------------------

eDriverResult Temperature_Init(
    stTemperatureDriver *driver,
    const stTemperatureConfig *config)
{
    if (driver == NULL || config == NULL) {
        return DRIVER_INVALID_PARAM;
    }

    if (config->readCallback == NULL ||
        config->context == NULL) {
        return DRIVER_INVALID_PARAM;
    }

    driver->config = *config;

    driver->rawTemperature = 0.0f;
    driver->calibratedTemperature = 0.0f;
    driver->status = TEMP_NORMAL;
    driver->initialized = 1U;

    return DRIVER_OK;
}

// --------------------------------------------
// 6. SENSOR PROCESSING
// --------------------------------------------

eDriverResult Temperature_Process(
    stTemperatureDriver *driver)
{
    // Step 1: Validate driver
    if (driver == NULL) {
        return DRIVER_INVALID_PARAM;
    }

    // Step 2: Check initialization
    if (driver->initialized != 1U) {
        return DRIVER_NOT_INITIALIZED;
    }

    // Step 3: Validate callback and context
    if (driver->config.readCallback == NULL ||
        driver->config.context == NULL) {
        return DRIVER_INVALID_PARAM;
    }

    // Step 4: Read sensor using callback
    float rawValue = 0.0f;

    eDriverResult result = driver->config.readCallback(
        driver->config.context,
        &rawValue
    );

    // Step 5: Handle callback failure
    if (result != DRIVER_OK) {
        return result;
    }

    // Step 6: Apply calibration
    float calibratedValue =
        (rawValue * driver->config.calibration.gain) +
        driver->config.calibration.offset;

    // Step 7: Classify temperature
    eTemperatureStatus newStatus =
        Temperature_GetStatus(calibratedValue);

    // Step 8: Commit successful measurement
    driver->rawTemperature = rawValue;
    driver->calibratedTemperature = calibratedValue;
    driver->status = newStatus;

    return DRIVER_OK;
}

// --------------------------------------------
// 7. TEMPERATURE CLASSIFICATION
// --------------------------------------------

static inline eTemperatureStatus Temperature_GetStatus(
    float temperature)
{
    if (temperature < TEMP_MIN_LIMIT) {
        return TEMP_LOW;
    }
    else if (temperature <= TEMP_MAX_LIMIT) {
        return TEMP_NORMAL;
    }
    else {
        return TEMP_HIGH;
    }
}

// --------------------------------------------
// 8. SIMULATED SENSOR CALLBACK
// --------------------------------------------

eDriverResult SimulatedSensor_Read(
    void *context,
    float *rawTemperature)
{
    if (context == NULL || rawTemperature == NULL) {
        return DRIVER_INVALID_PARAM;
    }

    SimulatedSensor *source = (SimulatedSensor *)context;

    *rawTemperature = source->simulatedTemperature;

    return DRIVER_OK;
}

// --------------------------------------------
// 9. SIMULATED FAILURE CALLBACK
// --------------------------------------------

eDriverResult SimulatedSensor_Fail(
    void *context,
    float *rawTemperature)
{
    (void)context;
    (void)rawTemperature;

    return DRIVER_ERROR;
}

// --------------------------------------------
// 10. STATUS TEXT HELPER
// --------------------------------------------

const char *Temperature_StatusText(
    eTemperatureStatus status)
{
    switch (status) {

        case TEMP_LOW:
            return "LOW";

        case TEMP_NORMAL:
            return "NORMAL";

        case TEMP_HIGH:
            return "HIGH";

        default:
            return "UNKNOWN";
    }
}
