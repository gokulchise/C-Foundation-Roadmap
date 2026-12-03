Exercise 28 - Context Pointer with Separate Configuration Structure 

1. Learning objective:
    In Exercise 27, we stored th ecalibration offset directly inside the "SensorDriver" structure. 

Today, we'll separate:
    - Driver interface: Defines how to read the sensor. 
    - Sensor configuration: Stores sensor-specific parameters. 
    - Context pointer: Connects the driver callback to its configuration. 
This separation makes the driver more reusable. 

2. Problem statement:
Imagine your embedded product has two temperature sensors. 
    Parameter               Sensor 1            Sensor 2 
    Sensor name             Temperature 1       Temperature 2
    Raw temperature         30.0 C              40.0 C 
    Calibration offset      +2.5 C              -1.2 C 
    Calibrated temperature  32.5 C              38.8 C 

Both sensors use the same callback function, but each has its own configuration. 

3. Structure definitions:
Use these two structures:
- Sensor configuration:
    typedef struct {
        float rawTemperature;
        float calibrationOffset;

    } SensorConfig;

- Sensor driver interface:
    typedef struct {
        const char *name;
        float (*read) (void *context);
        void *context;
    
    } SensorDriver;

4. Requirements:
    1. Define both structures. 
    2. Implement a common function named "read_temperature()".
    3. Accept "void *context" in the callback.
    4. Convert the context pointer into "SensorConfig *".
    5. Calculate calibrated temperature using the configuration.
    6. Create two separate "SensorConfig" instances. 
    7. Create two "SensorDriver" instances. 
    8. Pass each configuration address through the driver's "context" member. 
    9. Use a loop to read both sensors. 
    10. Display sensor name, raw temperature, calibration offset and calibrated temperature. 

5. Expected output:
    Temperature 1 
    Raw Temperature                 : 30.00 C 
    Calibration Offset              : 2.50 C 
    Calibrated Temperature          : 32.50 C 

    Temperature 2 
    Raw Temperature                 : 40.00 C 
    Calibration Offset              : -1.20 C 
    Calibrated Temperature          : 38.80 C 

6. Hints: 
-Pay attentionto these two statements:

    void *context;
This stores a generic pointer to the sensor configuration. 

    SensorConfig *config = (SensorConfig *)context;
This converts the generic pointer back into the configuration structure pointer. 

The key difference from Exercise 27:
    The driver interface and sensor configuration are now separate structures.