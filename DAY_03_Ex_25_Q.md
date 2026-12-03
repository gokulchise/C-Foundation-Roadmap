Day 3 - Exercise 25: Multiple sensor drivers 

Now let's extend this design to two different sensors. 

Imagine your embedded product contains:
    - Temperature sensor 
    - Voltage sensor 

Both sensors have their own initialization and reading functions, but they use the same 
"SensorDriver" interface. 

Task:
    1. Reuse the existing "SensorDriver" structure. 
    2. Implement two initialization functions:
        - initTemperatureSensor();
        - initVoltageSensor();
    3. Implement two reading functions:
        - readTemperature();
        - readVoltage();
    4. Create an array of two "SensorDriver" structures. 
    5. Use a loop to initialize and read both sensors.

Example structure initialization:
    SensorDriver sensors[2] = {
    
        { "Temperature", initTemperatureSensor, readTemperature },
        { "Voltage", initVoltageSensor, readVoltage }

    };

Expected simulated readings:
    Sensor              Reading 
    Temperature         35.50 C 
    Voltage             3.30 V 

- Important concent: The application can operate different sensors through the same interface 
without needing to know their individual implementation details. 
- This is the foundation of a simple hardware abstraction layer (HAL)

*/

// Day 3 - Exercise 25: Multiple sensor drivers..
/*
Now let's extend the design to two different sensors.
Imagine your embedded product contains:
-> Temeprature sensor 
-> Voltage sensor 

Both sensors have their own initialization and reading functions, but they use the same "SensorDriver" interface.
