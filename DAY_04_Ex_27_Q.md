Day 4 - Exercise 27: Function Pointers with Context Pointers

1. Concept:
- In embedded firmware, multiple sensors may use the same driver function but have different configurations. 
- A "void *context" pointer allows us to pass sensor-specific information to a common callback function. 

2. Problem statement:
Imagine your embedded product has two temperature sensors:
    - Sensor 1: Calibration offset = +2.5 C 
    - Sensor 2: Calibration offset = -1.5 C
Both sensors use the same reading function, but each has a different calibration offset. 

Task: To implement a common sensor driver interface.

3. Structure definition:
    typedef struct {
        const char *name;
        float calibrationOffset;

        float (*read)(void *context);
    
    } SensorDriver;

4. Requirements:
    1. Create a "SensorDriver" structure. 
    2. Implement a common function named "readTemperature()".
    3. Pass a sensor structure through the "void *context" parameter. 
    4. Inside "readTemperature()", retrieve the sensor's calibration offset. 
    5. Apply the calibration offset to the raw temperature. 
    6. Create two sensor instances with different calibration offsets. 
    7. Call the same reading function for both sensors. 
    8. Display the calibrated temperature of each sensor. 

5. Expected output:
    Assume both sensors have a raw temperature of 30.0 C.

    Temperature Sensor 1 
    Raw Temperature             : 30.00 C 
    Calibration Offset          : 2.50 C 
    Calibrated Temperature      : 32.50 C 

    Temperatuer Sensor 2 
    Raw Temperature             : 30.00 C 
    Calibration Offset          : -1.50 C 
    Calibrated Temperature      : 28.50 C 

6. Hints:
    - Use "void *context" to pass the sensor-specific data. 
    - Convert the context pointer back to the appropriate structure pointer inside the callback. 
    - Use '->' to access structure members through a pointer. 
    - The same callback should work for both sensors. 