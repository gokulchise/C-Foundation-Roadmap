Day 4 — Exercise 33: Constant Pointers

1. Learning objective
In Exercise 32, you learned about a pointer to constant data:
    const SensorConfig *configPtr;

This allows the pointer to change its address, but prevents modification of data through that pointer.
In Exercise 33, you will learn the opposite concept: a constant pointer to mutable data.
    SensorConfig *const configPtr = &config;

Here, the pointer cannot be reassigned to another address, but the data it points to can be modified.

This concept is useful in embedded firmware for maintaining a fixed reference to a peripheral's runtime state or a specific hardware register block.

2. Theory — Constant pointer
Consider:
    int value1 = 100;
    int value2 = 200;

    int *const ptr = &value1;

The pointer "ptr" always refers to "value1".
    *ptr = 150;       // Valid: modifies value1

    ptr = &value2;    // Invalid: pointer cannot be reassigned

The important distinction:
Declaration	            Modify data through pointer?	Reassign pointer?
const int *ptr	                No	                        Yes
int *const ptr	                Yes	                        No
const int *const ptr	        No	                        No

Remember: Read a declaration from the variable name outward. In int *const ptr, const applies to the pointer itself.

3. Problem statement
Imagine an embedded system with three temperature sensors.

Each sensor has a dedicated runtime configuration that must be updated during calibration.
Sensor ID	    Raw temperature	    Initial offset	    Offset adjustment
1	                30.0°C	            +1.5°C	            +0.5°C
2	                35.0°C	            −2.0°C	            +1.0°C
3	                28.0°C	            +0.5°C	            −0.2°C

Your task is to update each sensor's calibration offset and calculate its new calibrated temperature using a constant pointer.

The formulas are:   
    New offset = Initial Offset + Adjustment 
    Tcalibrated = Traw + New Offset 

4. Structure definition
Use the following structure:
typedef struct {

    int sensorID;
    float rawTemperature;
    float calibrationOffset;
    float calibratedTemperature;

} TemperatureSensor;

5. Your programming tasks
1. Define SENSOR_COUNT as '3'.
2. Create an array of three "TemperatureSensor" structures using the given values.
3. Create a separate array containing the three offset adjustments.
4. Use a for loop to process each sensor.
5. Inside the loop, declare and initialize a constant pointer to the current sensor:
    TemperatureSensor *const sensorPtr = &sensors[iCount];
6. Update "calibrationOffset" using the corresponding adjustment.
7. Calculate and store "calibratedTemperature".
8. Display the sensor ID, raw temperature, updated offset and calibrated temperature using the '->' operator.

Programming constraints
- Use TemperatureSensor "*const sensorPtr".
- Initialize the constant pointer when it is declared.
- Do not reassign "sensorPtr" after initialization.
- Use '->' for accessing and updating structure members.
- Do not use global variables.
- Do not create separate processing functions for each sensor.

6. Expected output
Sensor ID               : 1
Raw Temperature         : 30.00 C
Updated Offset          : 2.00 C
Calibrated Temperature  : 32.00 C

Sensor ID               : 2
Raw Temperature         : 35.00 C
Updated Offset          : -1.00 C
Calibrated Temperature  : 34.00 C

Sensor ID               : 3
Raw Temperature         : 28.00 C
Updated Offset          : 0.30 C
Calibrated Temperature  : 28.30 C

7. Embedded engineering connection
- Consider an MCU peripheral driver with a fixed reference to its runtime state:
typedef struct {
    unsigned int baudRate;
    unsigned int timeoutMs;
} UARTConfig;

UARTConfig uart1 = {9600, 100};
UARTConfig *const uartPtr = &uart1;

- You can update its configuration:
uartPtr->baudRate = 115200;   // Valid
uartPtr->timeoutMs = 200;     // Valid

- But you cannot reassign the pointer:
UARTConfig uart2 = {19200, 100};
uartPtr = &uart2;             // Invalid

In a real MCU, updating a software configuration structure does not automatically reconfigure the hardware. The driver must apply the new settings to the peripheral registers.
