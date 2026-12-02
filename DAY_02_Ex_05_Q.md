Day 2 - Exercise 5: Check a s sensor's operating status 

Task:
    Write a C program that reads three integer values:
        - temperature.
        - voltage_mV ( voltage in millivolts ).
        - sensorFault ( 0 = no fault, 1 = fault detected ).

    The system is operating normally only when all three conditions are satisfied:
        - Temperature is between 10 and 50 inclusive. 
        - Voltage is between 3000 and 3600 mV inclusive.
        - No sensor fault is detected. 
        
    Otherwise, print a warning. 
    
Example 1:
    Temperature: 25 
    Voltage (mV): 3300 
    Sensor fault (0/1): 0 
    System operating normally 
    
Example 2:
    Temperature: 25 
    Voltage (mV): 3300 
    Sensor fault (0/1): 1 
    Warning: Check operating conditions 
    
Hints:
    1. Use "int" variables for all three inputs.
    2. Validate each "scanf()" call.
    3. Check that "sensorFault" is either '0' or '1'.
    4. Use "&&" to combine the temperature and voltage range checks with the no-fault condition. 
    5. Use "!sensorFault" to express that no fault is present. 