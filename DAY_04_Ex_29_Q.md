Day 4 - Exercise 29: Generic Callback Interface 

This is "polymorphic behaviour" through function pointers: different functions are invoked through a common interface.

1. Learning objective:
    In Exercise 28, we used a common callback function for two temperature sensors. 

Today, we'll extend that design to support "different sensor types using a common driver interface".

You'll learn:
    - Generic callback interfaces. 
    - Function pointers with "void *context".
    - Separate sensor configuration structures. 
    - Reusable sensor processing functions. 
    - Runtime selection of sensor operations. 

2. Problem statement:
Imagine your embedded product has three different sensors:
    Parameter               Temperature             Voltage             Pressure 
    Raw value               35.0                    2.5                 100.0 
    Processing operation    Add 2.5                 Multiply by 3.3     Multiply by 0.5 
    Expected result         37.5 C                  8.25 V              50.0 kPa 

Each sensor has a different processing function, but all sensors must use the same driver interface. 

3. Structure definitions:
A. Sensor configuration:
    typedef struct {
        float rawValue;
        float parameter;

    } SensorConfig;

B. Generic sensor driver interface:
    typedef struct {
        const char *name;
        float (*process)(void *context);
        void *context;
    
    } SensorDriver;

4. Tasks:
    1. Define the "SensorConfig" structure. 
    2. Define the generic "SensorDriver" structure. 
    3. Implement three separate processing functoins:
        - processTemperature()
        - processVoltage()
        - processPressure()
    4. Each function must accept a "void *context".
    5. Conver the context pointer into "SensorConfig *".
    6. Apply the appropriate calculation. 
    7. Create three sensor configuration instances. 
    8. Create three driver instances and assign their respective callbacks. 
    9. Use a loop to execute all three callbacks. 
    10. Display the sensor name, raw value, parameter and processed result. 

5. Expected output:
    Temperature Sensor 
    Raw Value               : 35.00 
    Parameter               : 2.50 
    Processed Value         : 37.50 C 

    Voltage Sensor 
    Raw Value               : 2.50 
    Parameter               : 3.30 
    Processed Value         : 8.25 V 

    Pressure Sensor 
    Raw Value               : 100.00 
    Parameter               : 0.50 
    Processed Value         : 50.00 kPa 