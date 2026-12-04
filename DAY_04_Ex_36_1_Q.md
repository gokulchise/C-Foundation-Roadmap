Day 4 — Exercise 36: Modular Driver Design with validation

1. What is a modular driver?
A modular driver separates the application from the details of communicating with a hardware device.

Consider an embedded temperature-monitoring system:

                            Application Layer (main.c)
                Initializes sensors, requests readings, displays results
                                        |
                                        |   Driver API
                                        |
                    Temperature Driver (temperature_driver.c)
                    Reads, calibrates, classifies, reports errors
                                        |
                                        |   Read callback + context
                                        |
                            Hardware Abstraction Layer
                        ADC / I²C / SPI / simulated sensor

The application should not need to know whether a temperature reading comes from an ADC, an I²C sensor, or a simulated device.

The driver obtains the reading through a callback function.
Why is this important?
Suppose your firmware initially uses an ADC-connected NTC thermistor, but later changes to an I²C temperature sensor.

With a well-designed driver, you can change the hardware-reading callback without rewriting the calibration and status-classification logic.

This principle is called separation of concerns.

2. Your project — Temperature Sensor Driver
Develop a system that manages three simulated temperature sensors.

Each sensor has its own calibration settings and a context pointer identifying its data source.

Sensor configuration
Sensor ID	    Raw temperature	    Gain	Offset
1	            30.00°C	            1.05	+1.50°C
2	            35.00°C	            0.95	−2.00°C
3	            42.00°C	            1.10	+0.50°C

Calibration formula:    Tcalibrated = (Traw * gain) + offset 

Status classification:
Condition	                            Status
Temperature below 20°C	                LOW
Temperature from 20°C through 40°C	    NORMAL
Temperature above 40°C	                HIGH

3. Driver architecture
Your driver will contain four important elements.

A. Configuration structure
Stores the sensor ID, calibration gain, offset, callback, and callback context.

B. Driver structure
Stores the configuration, most recent temperatures, status, and initialization state.

C. Read callback
Reads a raw temperature through a function pointer using a void * context.

D. Driver API
Provides initialization, sensor processing, and status retrieval functions.

4. Required data types
You may use the following definitions as your starting interface.
A. Driver return codes
typedef enum {
    DRIVER_OK = 0,
    DRIVER_ERROR,
    DRIVER_INVALID_PARAM,
    DRIVER_NOT_INITIALIZED
} DriverResult;

Distinguish between:
- DRIVER_OK: Operation completed successfully.
- DRIVER_ERROR: Sensor reading failed.
- DRIVER_INVALID_PARAM: A required pointer or configuration value is invalid.
- DRIVER_NOT_INITIALIZED: Processing was requested before initialization.

B. Temperature status
typedef enum {
    TEMP_LOW = 0,
    TEMP_NORMAL,
    TEMP_HIGH
} TemperatureStatus;

C. Calibration structure
typedef struct {
    float gain;
    float offset;
} Calibration;

D. Hardware read callback
typedef DriverResult (*TemperatureReadCallback)(
    void *context,
    float *rawTemperature
);

Understand the callback carefully:
- context identifies the sensor's data source.
- rawTemperature is an output parameter.
- The function returns a DriverResult indicating success or failure.
The callback must write a valid reading to *rawTemperature only when it returns DRIVER_OK.

E. Driver configuration
typedef struct {
    uint8_t sensorID;
    Calibration calibration;
    TemperatureReadCallback readCallback;
    void *context;
} TemperatureConfig;

F. Driver object
typedef struct {
    TemperatureConfig config;
    float rawTemperature;
    float calibratedTemperature;
    TemperatureStatus status;
    uint8_t initialized;
} TemperatureDriver;

Notice the nesting:
TemperatureDriver
    └── TemperatureConfig
          ├── sensorID
          ├── Calibration
          │     ├── gain
          │     └── offset
          ├── readCallback
          └── context

You will access members such as:
driver->config.calibration.gain
driver->config.readCallback
driver->config.context

5. Required driver functions
Implement the following four functions yourself.
- Function 1 — Initialize the driver
DriverResult Temperature_Init(
    TemperatureDriver *driver,
    const TemperatureConfig *config
);

Requirements: 
Validate both pointers and the callback, copy the configuration into the driver, initialize measurement fields and status, 
then set initialized = 1. Return DRIVER_INVALID_PARAM for invalid inputs.

- Function 2 — Process one sensor
DriverResult Temperature_Process(
    TemperatureDriver *driver
);

Requirements: Validate the driver pointer and initialization state, invoke the configured callback, check its return code, apply calibration, and update the status.
If the callback fails, return its error result without changing the last successful measurement or status.

- Function 3 — Classify temperature
static inline TemperatureStatus Temperature_GetStatus(
    float temperature
);
Requirements: Return LOW, NORMAL, or HIGH using the same boundaries as Exercise 35.

- Function 4 — Simulate a hardware reading
DriverResult SimulatedSensor_Read(
    void *context,
    float *rawTemperature
);

Requirements: 
Validate both pointers, read the value from the context, 
write it to the output parameter, and return DRIVER_OK.

6. Understanding the context pointer
For this exercise, use a simulated sensor source:
typedef struct {
    float simulatedTemperature;
} SimulatedSensor;

Example:
SimulatedSensor sensorSource = {30.0f};

The callback receives the source through void *context.
Inside your callback, you'll need to convert it back to the appropriate pointer type.

Hint:
SimulatedSensor *source = (SimulatedSensor *)context;

- Then ask yourself: How can you retrieve source->simulatedTemperature and place it into the callback's output parameter?
- Do not hardcode 30.0f inside the callback. The same callback must work for all three sensors.

7. Processing flow

                            Initialize driver
                                    |   
                    Validate driver and configuration
                                    |
                        Call hardware read callback
                                    |
                        Check callback return code
                                    |
        Success                                     Failure
Calibrate → Classify → Store            Return error; preserve previous result

Important firmware design rule: Don't overwrite the last valid sensor reading with invalid data when a hardware operation fails.

8. Your programming tasks
Complete the following requirements in your own C program:
1. Declare the enums, callback type, and structures.
2. Implement the four required functions.
3. Create three "SimulatedSensor" objects containing 30.0°C, 35.0°C, and 42.0°C.
4. Create three "TemperatureConfig" objects with their respective IDs, calibration parameters, callback function, and context pointers.
5. Create an array of three "TemperatureDriver" objects.
6. Initialize all drivers using a single loop, checking each return code.
7. Process all sensors using a second loop, checking each return code.
8. Display each sensor's ID, raw temperature, calibrated temperature, and status text.
9. Count and display LOW, NORMAL, and HIGH sensors.
10. Test invalid pointers, an uninitialized driver, and a callback failure.
For a callback-failure test, you can create a separate test callback that returns DRIVER_ERROR without writing to its output parameter.
Programming constraints
- Use standard C11.
- Use "stdint.h" for fixed-width integer types.
- No dynamic memory allocation.
- No global mutable variables.
- Do not hardcode individual sensor results.
- Use the same read callback implementation for all three normal sensors.
- Do not call the simulated read function directly from "main()""; access it through the driver's callback.
- Keep driver logic separate from application-level printing and summary counting.
- You may write the program in one ".c" file for this exercise, with functions separated logically.

9. Expected output
------ TEMPERATURE DRIVER SYSTEM ------

Sensor ID               : 1
Raw Temperature         : 30.00 C
Calibrated Temperature  : 33.00 C
Status                  : NORMAL
Driver Result           : OK

Sensor ID               : 2
Raw Temperature         : 35.00 C
Calibrated Temperature  : 31.25 C
Status                  : NORMAL
Driver Result           : OK

Sensor ID               : 3
Raw Temperature         : 42.00 C
Calibrated Temperature  : 46.70 C
Status                  : HIGH
Driver Result           : OK

------ SENSOR SUMMARY ------
Total Sensors           : 3
LOW                     : 0
NORMAL                  : 2
HIGH                    : 1