Day 3 - Exercise 4: Return a sensor status 

Let's apply functions to embedded firmware. 

Scenario: A temperature-monitoring function checks whether a reading exceeds 30 C.

Write a complete C program with these requirements:
    1. Define "int isTemperatureHigh(int temperature)".
    2. Return '1' if the temperature is greater than 30.
    3. Return '0' otherwise.
    4. Call the function with "25" and "35".
    5. Print "Temperature HIGH" or "Temperature NORMAL" for each reading. 

Important: 
    - The function should return a status, not print the message itself. 
    - Let "main()" decide what to display based on the returned value. 