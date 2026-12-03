Exercise 24 - Sensor driver interface 

Next, let's take this one step closer to a real embedded driver.

Imagine each sensor has two operations:
    1. init() -> Initialize the sensor. 
    2. read() -> retrieve a sensor reading. 

We'll create a structure containing "two function pointer".

    typedef struct {
        const char *name;
        int (*init)(void);
        float (*read)(void);
    
    } SensorDriver;

Task: To create two simulated sensor drivers and use a common interface to initialize and read them.

This introduces a foundational design pattern used in hardware abstraction layers (HALs).

*/

// Exercise 24 - Sensor driver interface..
/*
Next, let's take this one step closer to a real embedded driver.

Imagine each sensor has two operations:
1. init()   - initialize the sensor.
2. read()   -> retrieve a sensor reading.

We'll create a structure containing two function pointers:

Your task will be to create two simulated sensor drivers and use a common interface to initialize and read them..

This introduces a foundational design pattern used in hardware abstraction layers (HALs).