Day 3 - Exercise 23: Function pointers with structures. 

Let's take another step toward real embedded firmware architecture. 

Imagine you have multiple sensors, and each sensor has:
    - A sensor name.
    - A raw input value. 
    - A processing function. 

Define a structure:
    typedef struct {

        const char *name;
        float (*process) (float);
    
    } Sensor;

Your task:
    1. Implement the three processing functions from Exercise 22. 
    2. Create an array of three "Sensor" structures. 
    3. Initialize each structure with its sensor name and corresponding function pointer. 
    4. Use a loop to display all sensor names. 
    5. Select a sensor using the user's input. 
    6. Execute its processing function through the structure member. 

Expected structure initialization:
    Sensor sensors[3] = {

        { "Temperature", processTemperature },
        { "Voltage", processVoltage },
        { "Pressure", processPressure }
    
    };

For raw values "250, 100, and 200", expected outputs are:
    Sensor              Processed value 
    Temperature         25.00
    Voltage             330.00 
    Pressure            100.00 

- Key concept to learn: A structure can store both data and a function pointer. 
- This is widely useful when designing modular embedded drivers and hardware abstraction layers. 