Day 3 - Exercise 26: Add error handling to sensor driver

Let's make your driver interface more robust. 

Task: Modify Exercise 25 with these requirements:
    1. Temperature sensor initialization returns success "(1)".
    2. Voltage sensor initialization returns failure "(0)".
    3. Read only sensors whose initialization succeeds. 
    4. Maintina a status array to track initialization results. 
    5. Print the sensor name, initialization status, and reading only when valid. 

Expected output:
    Temperature Sensor: Initialization SUCCESS 
    Temperature Sensor: Reading = 35.50 

    Voltage Sensor: Initialization FAILED 

Concept being practiced: Error handling, driver status management, and safe callback execution. 
