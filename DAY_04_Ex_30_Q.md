Day 4 – Exercise 30: Function Pointers with Return Status.

1. Learning objective
In Exercise 29, your callback functions returned processed sensor values directly.

In real embedded firmware, a driver operation can fail because of:
- Sensor initialization failure.
- Communication errors.
- Invalid configuration.
- Sensor disconnection.
- Invalid sensor readings.
Today, we'll separate the operation status from the sensor data.

2. Problem statement
Imagine your embedded product has three sensors:
Sensor	Initialization	Raw value	Processing
Temperature	Success	35.0	Add 2.5
Voltage	Failure	2.5	Multiply by 3.3
Pressure	Success	100.0	Multiply by 0.5

Each sensor has:
- An initialization callback.
- A processing callback.
- Its own configuration.
- A status indicating whether initialization succeeded.

3. Structure definitions
A. Sensor configuration
typedef struct
{
    float rawValue;
    float parameter;
    const char *unit;

} SensorConfig;

B. Sensor driver interface
typedef struct
{
    const char *name;

    int (*init)(void *context);

    int (*process)(void *context, float *result);

    void *context;

} SensorDriver;

Here:
- init() returns 1 for success and 0 for failure.
- process() returns 1 for success and 0 for failure.
- result receives the processed sensor value.
- context points to the corresponding sensor configuration.

4. Your tasks
1. Define the SensorConfig structure.
2. Define the SensorDriver structure.
3. Implement three initialization functions:
   - initTemperature()
   - initVoltage()
   - initPressure()
4. Implement three processing functions:
   - processTemperature()
   - processVoltage()
   - processPressure()
5. Each function must accept the appropriate context pointer.
6. Processing functions must store the result using the output pointer.
7. Return 1 for success and 0 for failure.
8. Create three sensor configuration instances.
9. Create three sensor driver instances.
10. Use a loop to initialize each sensor.
11. Execute the processing callback only if initialization succeeds.
12. Display initialization status and processed readings.

5. Expected output
Temperature Sensor
Initialization : SUCCESS
Raw Value      : 35.00
Processed Value: 37.50 C

Voltage Sensor
Initialization : FAILED
Processing     : SKIPPED

Pressure Sensor
Initialization : SUCCESS
Raw Value      : 100.00
Processed Value: 50.00 kPa

6. What you should understand after this exercise
Previous design	                            This design
Function returns sensor value	            Function returns operation status
Error may be confused with valid data	    Error and data are separate
Simple callback	                            Callback with status and output parameter
Limited error handling	                    Explicit failure handling