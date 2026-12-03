Day 3 - Exercise 22: Function pointer array with sensor callbacks.

Let's now move from a calculator to an embedded-systems application. 

Imagine a device with three sensors:
    1. Temperature sensor.
    2. Voltage sensor. 
    3. Pressure sensor. 
Each sensor has a different processing function.

Task: Create an array of three function pointers and use it to select the appropriate sensor-processing function. 

Function declarations:
    float processTemperature(float rawValue);
    float processVoltage(float rawValue);
    float processPressure(float rawValue);
    
Use these example conversion rules:
    Sensor          Conversion 
    Temperature     rawValue / 10.0f 
    Voltage         rawValue * 3.3f 
    Pressure        rawValue * 0.5f 
    
Requirements:
    1. Declare a function-pointer array containing three functions. 
    2. Assign each sensor-processing function to its respective array index. 
    3. Ask the user to select a sensor: "1, 2, or 3".
    4. Read a floating-point raw sensor value. 
    5. Call the selected function using the function-pointer array. 
    6. Display the processed sensor value. 
    
Expected test examples:
    Sensor          Raw input       Expected output 
    Temperature     250             25.00 
    Voltage         100             330.00 
    Pressure        200             100.00 
    
Hint:
    flot (*sensorFunctions[3])(float);
    
This exercise introduces a pattern that can be adapted to sensor drivers and modular signal-processing software. 
