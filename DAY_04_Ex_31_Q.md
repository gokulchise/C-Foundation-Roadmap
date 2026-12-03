Day 4 – Exercise 31: Structure Pointers.

1. Learning objective
In previous exercises, you used structures and pointers separately. Today, you'll learn how to access structure members through a structure pointer.

In embedded firmware, structure pointers are commonly used for:
- Passing sensor data to driver functions.
- Accessing peripheral configuration.
- Managing UART, ADC and timer configurations.
- Avoiding unnecessary structure copying.
- Implementing modular driver interfaces.

2. Problem statement
Imagine you have three temperature sensors in an embedded product.
Sensor	Raw temperature	Offset
Sensor 1	35.0	2.5
Sensor 2	28.0	1.5
Sensor 3	40.0	-1.0

Your task is to calculate the calibrated temperature of each sensor using a structure pointer.

3. Structure definition
Use this structure:
typedef struct {

    int sensorID;
    float rawTemperature;
    float calibrationOffset;
    float calibratedTemperature;

} TemperatureSensor;

4. Your tasks
1. Create three TemperatureSensor structure instances.
2. Initialize each sensor with the given values.
3. Create a pointer to TemperatureSensor.
4. Assign the address of each sensor instance to the pointer inside a loop.
5. Access structure members using the -> operator.
6. Calculate calibrated temperature:
    Tcalibrated = Traw + Toffset
7. Store the result in calibratedTemperature.
8. Display all sensor information.

5. Expected output
Sensor ID: 1
Raw Temperature: 35.00 C
Calibration Offset: 2.50 C
Calibrated Temperature: 37.50 C

Sensor ID: 2
Raw Temperature: 28.00 C
Calibration Offset: 1.50 C
Calibrated Temperature: 29.50 C

Sensor ID: 3
Raw Temperature: 40.00 C
Calibration Offset: -1.00 C
Calibrated Temperature: 39.00 C

6. Important concept to understand
Consider these two ways of accessing a structure member:

    sensor.rawTemperature
Direct structure variable access.

    sensorPtr->rawTemperature
Structure pointer access.

The arrow operator is equivalent to: (*sensorPtr).rawTemperature