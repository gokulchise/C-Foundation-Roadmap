Day 4 — Exercise 34: Array of Structures

1. Learning objective
In Exercise 33, you learned about constant pointers and how to modify structure members through a fixed pointer.

Today, you will learn how to manage multiple sensor records efficiently using an array of structures.

In embedded firmware, arrays of structures are commonly used for:
- Managing multiple sensors connected to an MCU.
- Maintaining UART, SPI, I2C and ADC channel configurations.
- Tracking device status and fault conditions.
- Implementing sensor monitoring systems.
- Processing multiple devices using a single loop.

2. Theory — What is an array of structures?
Consider a structure:
typedef struct {
    int sensorID;
    float temperature;
    int status;
} TemperatureSensor;

You can create individual variables:
TemperatureSensor sensor1;
TemperatureSensor sensor2;
TemperatureSensor sensor3;

But when you have many sensors, maintaining separate variables becomes difficult.
- Instead, create an array:
TemperatureSensor sensors[3];

- Accessing array members
sensors[0].temperature = 30.0f;
sensors[1].temperature = 45.0f;

- You can also use a structure pointer:
TemperatureSensor *ptr = &sensors[0];
ptr->temperature = 30.0f;

- Remember:
sensors[i].temperature "is equivalent to" -> (sensors + i)->temperature

3. Problem statement — Multi-sensor temperature monitoring
Imagine an embedded controller monitoring five temperature sensors.

Each sensor has a unique ID, temperature reading, and operational status.

Your task is to analyze all sensor readings and update their status automatically.
Sensor input data
Sensor ID	Temperature
1	        28.5°C
2	        35.0°C
3	        42.5°C
4	        18.0°C
5	        50.0°C

Temperature classification rules
Temperature condition	        Status
Below 20.0°C	                LOW
20.0°C to 40.0°C inclusive	    NORMAL
Above 40.0°C	                HIGH

For this exercise, use the following status codes:
#define STATUS_LOW       0
#define STATUS_NORMAL    1
#define STATUS_HIGH      2

4. Structure definition
Use this structure:
typedef struct {

    int sensorID;
    float temperature;
    int status;

} TemperatureSensor;

Here:
- "sensorID" identifies the sensor.
- "temperature" stores the measured temperature.
- "status" stores the classification result.

5. Your programming tasks
Implement the complete program yourself.
1. Define "SENSOR_COUNT" as 5.
2. Define the three status macros.
3. Declare the "TemperatureSensor" structure.
4. Create and initialize an array of five structures with the given sensor IDs and temperatures.
5. Initialize each sensor's status to "STATUS_NORMAL" initially.
6. Use a single "for" loop to process all sensors.
7. Classify each temperature using "if, else if, and else.""
8. Update the "status" member of each structure.
9. Print the sensor ID, temperature and corresponding status text (LOW, NORMAL, HIGH).
10. Count how many sensors have LOW, NORMAL and HIGH status.
11. Display the summary counts after processing all sensors.
Programming constraints
- Use an array of structures.
- Use "sensors[iCount].member" to access structure members.
- Do not create separate variables for individual sensors.
- Do not use global variables.
- Use one processing loop.
- Do not hardcode the status of any sensor.

6. Expected output
Sensor ID      : 1
Temperature    : 28.50 C
Status         : NORMAL

Sensor ID      : 2
Temperature    : 35.00 C
Status         : NORMAL

Sensor ID      : 3
Temperature    : 42.50 C
Status         : HIGH

Sensor ID      : 4
Temperature    : 18.00 C
Status         : LOW

Sensor ID      : 5
Temperature    : 50.00 C
Status         : HIGH

------ SENSOR SUMMARY ------
Total Sensors  : 5
LOW            : 1
NORMAL         : 2
HIGH           : 2

7. Embedded firmware connection
Suppose an MCU has five ADC channels connected to temperature sensors.

A practical firmware architecture might maintain their readings and statuses in a structure array:
typedef struct {
    unsigned int adcChannel;
    float temperature;
    int status;
} SensorData;

SensorData sensors[5];

During periodic execution, the firmware can read the ADC channels, convert the readings into temperature values, and update the corresponding status fields.

This pattern is useful in motor controllers, industrial monitoring, battery management systems, and environmental sensing.
