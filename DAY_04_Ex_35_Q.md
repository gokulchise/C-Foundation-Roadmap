Day 4 — Exercise 35: Nested Structures in C

Objective: Learn to organize sensor configuration, calibration parameters, and measurement results using nested structures.

In Exercise 34, you successfully implemented an array of structures to monitor five temperature sensors.

Now, we will go one level deeper: a structure containing another structure as a member.
1. What is a nested structure?
A nested structure is a structure that contains another structure as one of its members.

Consider an embedded temperature sensor that requires:
- Sensor identification
- Raw temperature measurement
- Calibration gain
- Calibration offset
- Calibrated temperature
- Sensor status

Instead of keeping all these fields in a single structure, we can group related data.
Example
typedef struct {
    float gain;
    float offset;
} Calibration;

typedef struct {
    int sensorID;
    float rawTemperature;
    Calibration calibration;
    float calibratedTemperature;
} TemperatureSensor;

Here, Calibration is a user-defined structure type, and calibration is a member of TemperatureSensor.

Nested structure layout:

TemperatureSensor
    sensorID — int
    rawTemperature — float
    calibration — Calibration
        gain — float
        offset — float
    calibratedTemperature — float

The Calibration object is stored as part of each TemperatureSensor object, not as a separate dynamically allocated object.

2. How to access nested structure members
First, declare a structure variable:
TemperatureSensor sensor1;

Assign its values:
sensor1.sensorID = 1;
sensor1.rawTemperature = 30.0f;

sensor1.calibration.gain = 1.05f;
sensor1.calibration.offset = 2.0f;

Notice:
sensor1.calibration.gain

This means:
1. sensor1 — Main structure variable
2. calibration — Nested structure member
3. gain — Member inside the nested structure

Access through a pointer:
TemperatureSensor *sensorPtr = &sensor1;

sensorPtr->calibration.gain = 1.05f;
sensorPtr->calibration.offset = 2.0f;

The following expressions are equivalent:
sensor1.calibration.gain

sensorPtr->calibration.gain

(*sensorPtr).calibration.gain

The last two are equivalent because "sensorPtr" points to "sensor1".


3. Exercise problem — Temperature sensor calibration system
Imagine you are developing firmware for an industrial temperature monitoring controller.

The MCU reads three temperature sensors. Each sensor has its own calibration gain and offset.

You must calculate the calibrated temperature and classify the sensor status.
Sensor configuration
Sensor ID	    Raw temperature	    Gain	Offset
1	                30.0°C	        1.05	+1.5°C
2	                35.0°C	        0.95	−2.0°C
3	                42.0°C	        1.10	+0.5°C

Calibration formula:
    Tcalibrated = (Traw * gain) + offset 

For senosr 1:
    Tcalibrated = (30.0 * 1.05) + 1.5 => Tcalibrated = 33.00 C 

4. Structure definitions
Use these two structures:
typedef struct {
    float gain;
    float offset;
} Calibration;

typedef struct {
    int sensorID;
    float rawTemperature;
    Calibration calibration;
    float calibratedTemperature;
    int status;
} TemperatureSensor;

Status classification
Use the calibrated temperature, not the raw temperature.

Calibrated temperature	        Status
Below 20.0°C	                LOW
20.0°C to 40.0°C inclusive	    NORMAL
Above 40.0°C	                HIGH

Define:
#define SENSOR_COUNT      3

#define STATUS_LOW        0
#define STATUS_NORMAL     1
#define STATUS_HIGH       2

#define TEMP_MIN_LIMIT    20.0f
#define TEMP_MAX_LIMIT    40.0f

5. Your programming tasks
Write the complete C program yourself.
1. Declare the "Calibration" structure.
2. Declare the "TemperatureSensor" structure containing "Calibration calibration".
3. Create an array of three "TemperatureSensor" objects.
4. Initialize the sensor ID, raw temperature, calibration gain, calibration offset, calibrated temperature (initially zero), and status (initially NORMAL).
5. Use a single "for" loop to process all sensors.
6. Calculate the calibrated temperature using the nested structure members.
7. Update the status using "if, else if, and else".
8. Display each sensor's ID, raw temperature, gain, offset, calibrated temperature, and status text.
9. Count the number of LOW, NORMAL, and HIGH sensors.
10. Display the sensor summary.
Programming constraints
- Use nested structures.
- Use an array of structures.
- Use "sensors[iCount].calibration.gain" and "sensors[iCount].calibration.offset".
- Do not use global variables.
- Do not hardcode the calibrated temperatures or statuses.
- Use one processing loop.
- Do not create separate processing functions for individual sensors.

6. Expected output
Sensor ID               : 1
Raw Temperature         : 30.00 C
Calibration Gain        : 1.05
Calibration Offset      : 1.50 C
Calibrated Temperature  : 33.00 C
Status                  : NORMAL

Sensor ID               : 2
Raw Temperature         : 35.00 C
Calibration Gain        : 0.95
Calibration Offset      : -2.00 C
Calibrated Temperature  : 31.25 C
Status                  : NORMAL

Sensor ID               : 3
Raw Temperature         : 42.00 C
Calibration Gain        : 1.10
Calibration Offset      : 0.50 C
Calibrated Temperature  : 46.70 C
Status                  : HIGH

------ SENSOR SUMMARY ------
Total Sensors           : 3
LOW                     : 0
NORMAL                  : 2
HIGH                    : 1


7. Embedded engineering connection
Nested structures are particularly useful when a peripheral driver contains multiple configuration categories.

For example:
typedef struct {
    unsigned int baudRate;
    unsigned int parity;
    unsigned int stopBits;
} UARTSettings;

typedef struct {
    unsigned int txPin;
    unsigned int rxPin;
} UARTPins;

typedef struct {
    UARTSettings settings;
    UARTPins pins;
    unsigned int timeoutMs;
} UARTConfig;

Access:
UARTConfig uart1 = {0};

uart1.settings.baudRate = 115200;
uart1.settings.parity = 0;

uart1.pins.txPin = 1;
uart1.pins.rxPin = 2;

uart1.timeoutMs = 100;
This approach keeps the firmware organized and improves readability as the driver grows.
